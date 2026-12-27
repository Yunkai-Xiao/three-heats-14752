#pragma once
#include "CardBook.h"
#include <algorithm>
#include <cstdint>
#include <utility>
#include <vector>

namespace Coal {
enum class Event { Heat, Feed, Strike, Quench, Empty, Cold, Hot, Scorch };
enum class Phase { Plan, Execute, NightEnd, Delivered, Incomplete, Shutdown };
struct Record {
    Stock Before{}, After{};
    Card Face = Card::Coal;
    Event Effect = Event::Heat;
    bool operator==(const Record&) const = default;
};

// One source of truth for the preview, the draw pile and the end-of-shift ledger.
inline Record Apply(Stock s, Card c)
{
    Record r{s, s, c, Event::Heat};
    switch (c) {
    case Card::Coal:
        s.Heat += 3;
        break;
    case Card::Mine:
        s.Wasted += std::max(0, s.Ore + 2 - MaxOre);
        s.Ore = std::min(MaxOre, s.Ore + 2);
        ++s.Heat;
        r.Effect = Event::Feed;
        break;
    case Card::Water:
        s.Heat = std::max(0, s.Heat - 3);
        r.Effect = Event::Quench;
        break;
    case Card::Hammer:
        if (!s.Ore) {
            ++s.Dry;
            r.Effect = Event::Empty;
        } else if (s.Heat < 3 || s.Heat > 5) {
            ++s.Misfires;
            r.Effect = s.Heat < 3 ? Event::Cold : Event::Hot;
        } else {
            --s.Heat;
            --s.Ore;
            ++s.Plates;
            r.Effect = Event::Strike;
        }
        break;
    }
    if (s.Heat >= HeatLimit) {
        ++s.Burns;
        s.Heat = 1;
        r.Effect = Event::Scorch;
    }
    r.After = s;
    return r;
}

using Offer = std::array<Card, 2>;
struct Plan {
    Deck Line = Initial;
    int Voucher = -1;
    bool operator==(const Plan&) const = default;
};
struct Shift {
    Stock Start{}, Cooled{};
    Plan Locked{};
    Offer Choice{};
    std::array<Record, Slots> Steps{};
    int Used = 0;
};
inline constexpr Deck Lessons[3] = {
    {Card::Coal, Card::Mine, Card::Hammer, Card::Hammer, Card::Water, Card::Mine},
    {Card::Coal, Card::Mine, Card::Hammer, Card::Water, Card::Hammer, Card::Mine},
    {Card::Coal, Card::Coal, Card::Mine, Card::Hammer, Card::Hammer, Card::Water}
};

// Index the reward by (seed, night). Looking at a preview or undoing never consumes RNG.
inline std::uint32_t Mix(std::uint32_t x)
{
    x ^= x >> 16;
    x *= 0x7feb352du;
    x ^= x >> 15;
    x *= 0x846ca68bu;
    return x ^ (x >> 16);
}
inline Offer Choices(unsigned seed, int night)
{
    const unsigned bits = Mix(seed + 0x9e3779b9u * unsigned(night + 1));
    constexpr Card stock[] = {Card::Coal, Card::Mine, Card::Water};
    if (night == 0) return {Card::Hammer, stock[bits % 3]};
    if (night == 1) return {Card::Hammer, bits % 3 == 2 ? Card::Water : Card::Coal};
    // A perfect contract requires fresh heat control even on the final night.
    const Card a = stock[bits % 3];
    const Card b = (bits & 8u) ? Card::Hammer : stock[(bits % 3 + 1) % 3];
    return {a, a==Card::Mine && b==Card::Hammer ? Card::Water : b};
}
inline Deck Deal(unsigned seed)
{
    Deck cards = Initial;
    if (seed != 17) {
        for (int i = Slots - 1; i > 0; --i)
            std::swap(cards[i], cards[Mix(seed + unsigned(i)) % unsigned(i + 1)]);
    }
    return cards;
}

class Run {
    std::vector<Plan> UndoStack;
    Deck Original{};
    void EnterNight(const Deck& d) {
        Original = d;
        Edit = {d, -1};
        UndoStack.clear();
        auto& night = History[Index];
        night.Start = Now;
        night.Choice = Choices(Seed, Index);
        State = Phase::Plan;
    }
public:
    std::array<Shift, Nights> History{};
    Stock Now{};
    Plan Edit{};
    Phase State = Phase::Plan;
    unsigned Seed = 17;
    int Index = 0;
    int Lesson = -1;

    explicit Run(unsigned seed = 17, int lesson = -1)
        : Seed(seed), Lesson(lesson >= 0 && lesson < 3 ? lesson : -1)
    {
        EnterNight(Lesson >= 0 ? Lessons[Lesson] : Deal(seed));
    }
    void Retry() { *this = Run(Seed, Lesson); }
    const Shift& Current() const { return History[Index]; }
    const Deck& Line() const { return State == Phase::Plan ? Edit.Line : Current().Locked.Line; }
    bool Editable() const { return State == Phase::Plan && Lesson < 0; }
    bool CanUndo() const { return Editable() && !UndoStack.empty(); }
    int DrawLeft() const { return Slots - Current().Used; }
    bool Exchange(int a, int b) {
        if (!Editable() || a < 0 || b < 0 || a >= Slots || b >= Slots
            || Edit.Line[a] == Edit.Line[b]) return false;
        UndoStack.push_back(Edit);
        std::swap(Edit.Line[a], Edit.Line[b]);
        return true;
    }
    bool Replace(int position, int side) {
        if (!Editable() || position < 0 || position >= Slots || side < 0 || side >= 2
            || Edit.Voucher != -1 || Edit.Line[position] == Current().Choice[side]) return false;
        UndoStack.push_back(Edit);
        Edit.Line[position] = Current().Choice[side];
        Edit.Voucher = side;
        return true;
    }
    bool Undo() {
        if (!CanUndo()) return false;
        Edit = UndoStack.back();
        UndoStack.pop_back();
        return true;
    }
    bool Restore() {
        const Plan start{Original, -1};
        if (!Editable() || Edit == start) return false;
        UndoStack.push_back(Edit);
        Edit = start;
        return true;
    }
    std::array<Record, Slots> Forecast() const {
        std::array<Record, Slots> row;
        Stock s = Current().Start;
        for (int i = 0; i < Slots; ++i) {
            row[i] = Apply(s, Line()[i]);
            s = row[i].After;
        }
        return row;
    }
    bool CleanNight(int j) const {
        if (Lesson>=0 || j<0 || j>=Nights) return false;
        const auto& n=History[j];
        const auto& a=n.Start;
        const auto& b=n.Cooled;
        return n.Used==Slots && n.Locked.Voucher>=0 && b.Plates-a.Plates==2
            && a.Burns==b.Burns && a.Wasted==b.Wasted && a.Dry==b.Dry && a.Misfires==b.Misfires
            && (j!=Nights-1 || b.Ore==0);
    }
    int Stamps() const {
        return int(CleanNight(0))+int(CleanNight(1))+int(CleanNight(2));
    }
    bool Seal() const { return State==Phase::Delivered && Stamps()==Nights; }
    bool Commit() {
        if (State != Phase::Plan) return false;
        History[Index].Locked = Edit;
        UndoStack.clear();
        State = Phase::Execute;
        return true;
    }
    bool Draw() {
        if (State != Phase::Execute) return false;
        auto& shift = History[Index];
        const int i = shift.Used++;
        Record& r = shift.Steps[i];
        r = Apply(Now, shift.Locked.Line[i]);
        Now = r.After;
        if (shift.Used == Slots) {
            // Damage interrupts the next shift, never a card in the current one.
            Now.Heat = std::max(0, Now.Heat - 1);
            shift.Cooled = Now;
            if (Now.Burns >= 2) State = Phase::Shutdown;
            else if (Index + 1 == Nights) State = Now.Plates >= Target ? Phase::Delivered : Phase::Incomplete;
            else State = Phase::NightEnd;
        }
        return true;
    }
    bool Recycle() {
        if (State != Phase::NightEnd) return false;
        const auto d = Current().Locked.Line;
        ++Index;
        EnterNight(d);
        return true;
    }
};
}

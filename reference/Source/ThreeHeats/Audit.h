#pragma once
#include "Furnace.h"
#include <sstream>
#include <string>

namespace Coal {
inline std::string Code(const Deck& cards)
{
    std::string text;
    for (Card c : cards) text.push_back(Label(c).Code);
    return text;
}

struct Report {
    int Tested = 0, Failed = 0;
    std::ostringstream Notes, Trace, Census;
    void Require(bool ok, const char* name) {
        ++Tested;
        if (!ok && ++Failed <= 10) Notes << "FAIL " << name << '\n';
    }
    void Group(int before, const char* title) {
        Notes << (Failed == before ? "PASS " : "FAIL ") << title << '\n';
    }
};

// Hand-calculated in order: heat / plates / ore / burns / failed-temperature strikes.
// Read before the one-degree night loss. Every digit is a bounded count in these cases.
inline void LessonsProof(Report& r, bool negative)
{
    const char* expected[3][Slots*Nights] = {
        {"40000","50200","41100","32000","02000","12200",
         "32200","42300","33200","24100","04100","14300",
         "34300","44300","35200","26100","06100","16300"},
        {"40000","50200","41100","11100","11101","21301",
         "41301","51301","42201","12201","12202","22302",
         "42302","52302","43202","13202","13203","23303"},
        {"40000","10010","20210","20211","20212","00212",
         "30212","60212","10322","10323","10324","00324"}
    };
    r.Trace << "line,night,position,card,heat_before,ore_before,heat,ore,plates,burns,bad_temp,dry,overflow,cooled\n";
    for (int i=0; i<3; ++i) {
        int start = r.Failed;
        Run g(17, i);
        r.Require(!g.Replace(2,0) && !g.Exchange(0,1), "immutable training");
        const int n = i==2 ? 2 : 3;
        for (int turn=0; turn<n; ++turn) {
            auto forecast = g.Forecast();
            r.Require(g.Commit(), "confirm once");
            for (int j=0; j<Slots; ++j) {
                r.Require(g.Draw(), "scheduled draw");
                const auto& rec = g.Current().Steps[j];
                r.Require(rec == forecast[j], "preview versus actual");
                const auto& a = rec.After;
                const auto* v = expected[i][turn*Slots+j];
                const int heat = negative && !i && !turn && !j ? 5 : v[0]-'0';
                r.Require(a.Heat==heat && a.Plates==v[1]-'0' && a.Ore==v[2]-'0'
                    && a.Burns==v[3]-'0' && a.Misfires==v[4]-'0', "five-state oracle");
                r.Trace << Code(g.Line()) << ',' << turn+1 << ',' << j+1 << ',' << Label(rec.Face).Code
                    << ',' << rec.Before.Heat << ',' << rec.Before.Ore << ',' << a.Heat << ',' << a.Ore
                    << ',' << a.Plates << ',' << a.Burns << ',' << a.Misfires << ',' << a.Dry << ','
                    << a.Wasted << ',' << (j==5 ? g.Now.Heat : -1) << '\n';
            }
            if (turn+1<n) r.Require(g.Recycle(), "recover discards");
        }
        const Phase result[] = {Phase::Delivered,Phase::Incomplete,Phase::Shutdown};
        r.Require(g.State==result[i] && !g.Recycle() && !g.Draw() && !g.Commit(), "final state");
        r.Notes << Code(g.Line()) << " plates=" << g.Now.Plates << " burns=" << g.Now.Burns
                << " bad_temp=" << g.Now.Misfires << " draws=" << n*Slots << ' ';
        r.Group(start,"training");
    }
}

inline void EditingProof(Report& r)
{
    int start = r.Failed;
    Run g;
    auto initial = g.Edit;
    r.Require(g.DrawLeft()==6 && !g.Draw() && !g.Recycle() && !g.Undo(), "entry");
    r.Require(!g.Replace(-1,0) && !g.Exchange(0,6) && !g.Replace(3,9) && !g.Exchange(3,4), "guard bad inputs");
    r.Require(g.Exchange(0,1) && g.Undo() && g.Edit==initial, "swap reversible");
    r.Require(!g.Replace(2,0) && g.Edit==initial, "same card costs nothing");
    r.Require(g.Replace(3,0) && !g.Replace(4,1), "exactly one reward");
    auto upgraded = g.Edit;
    r.Require(g.Exchange(3,4) && g.Forecast()[4].Effect==Event::Cold, "explicit cold hit");
    r.Require(g.Undo() && g.Edit==upgraded && g.Undo() && g.Edit==initial, "undo restores ticket");
    r.Require(g.Replace(3,0) && g.Restore() && g.Edit==initial && g.Undo() && g.Edit==upgraded, "restore is undoable");
    r.Require(Code(g.Line())=="CMHHWM" && g.Commit() && !g.Commit(), "new line locked");
    r.Require(!g.Replace(0,1) && !g.Exchange(0,2) && !g.Undo() && !g.Restore(), "locked cannot mutate");
    for (int i=0; i<6; ++i) {
        r.Require(g.Draw() && g.DrawLeft()==5-i && g.Current().Used==i+1, "draw + discard == six");
    }
    r.Require(g.State==Phase::NightEnd && g.Now.Ore==2 && g.Now.Heat==0 && g.Now.Plates==2, "night loss");
    auto old = g.Current().Steps;
    r.Require(g.Recycle() && g.DrawLeft()==6 && g.Edit.Voucher==-1 && !g.CanUndo()
        && g.Line()==upgraded.Line && g.Current().Start==g.Now && g.Index==1, "carry and refill");
    r.Require(g.Exchange(2,3)==false && g.Exchange(0,2) && g.History[0].Steps==old, "archive immutable");
    g.Retry();
    r.Require(g.Index==0 && g.Now==Stock{} && g.Edit==initial && g.History[0].Used==0
        && g.State==Phase::Plan && !g.CanUndo(), "restart cleared");
    r.Group(start,"construction, substitution, undo, commitment and history");

    start = r.Failed;
    for (int h=0; h<=6; ++h) for (int ore=0; ore<=3; ++ore) {
        Stock s; s.Heat=h; s.Ore=ore;
        auto p = Apply(s, Card::Hammer);
        const bool hit = ore && h>=3 && h<=5;
        r.Require(p.After.Plates==int(hit) && p.After.Ore==ore-hit && p.After.Heat==h-hit
            && p.After.Misfires==int(ore && !hit) && p.After.Dry==int(!ore), "hammer table");
        auto m = Apply(s,Card::Mine);
        r.Require(m.After.Ore+m.After.Wasted==ore+2 && m.After.Ore<=3
            && m.After.Burns==int(h==6), "ore cap plus scorch");
        r.Require(Apply(s,Card::Coal).After.Burns==int(h>=4), "coal threshold");
        r.Require(Apply(s,Card::Water).After.Heat==std::max(0,h-3), "quench floor");
    }
    Run damage;
    damage.Now.Plates=Target;
    damage.Edit.Line.fill(Card::Coal);
    damage.Commit();
    for (int i=0;i<5;++i) r.Require(damage.Draw()&&damage.State==Phase::Execute, "complete all 6");
    r.Require(damage.Draw() && damage.State==Phase::Shutdown, "damage overrides output");
    Run retry(17,2);
    for (int k=0;k<2;++k) {
        retry.Commit();
        while (retry.Draw()) {}
        if (k==0) retry.Recycle();
    }
    r.Require(retry.State==Phase::Shutdown,"stopped");
    retry.Retry();
    r.Require(retry.Lesson==2 && retry.Now==Stock{} && retry.DrawLeft()==6 && retry.Index==0
        && retry.Line()==Lessons[2] && !retry.History[1].Used, "shutdown retry");
    r.Group(start,"temperature boundaries, clamp, shutdown priority and retry");

    start = r.Failed;
    for (unsigned seed=0;seed<256;++seed) {
        Run a(seed), b(seed);
        r.Require(a.Line()==b.Line(), "seeded deal");
        for (int i=0;i<Nights;++i) {
            const auto pair = Choices(seed,i);
            r.Require(pair==Choices(seed,i) && pair[0]!=pair[1], "two distinct offers");
            if (i<2) r.Require(pair[0]==Card::Hammer, "first two nights allow hammer");
        }
        auto plan = a.Forecast();
        a.Exchange(1,2); a.Undo();
        r.Require(a.Forecast()==plan && a.Current().Choice==b.Current().Choice, "undo cannot reroll");
        // A legal route exists for every seed: recover the canonical order, then trade.
        for (int j=0;j<Slots;++j) {
            for (int k=j+1; k<Slots && a.Line()[j]!=Initial[j]; ++k)
                if (a.Line()[k]==Initial[j]) a.Exchange(j,k);
        }
        r.Require(a.Line()==Initial && a.Replace(3,0), "recover starting multiset");
        for (int j=0;j<3;++j) {
            r.Require(a.Commit(),"seeded lock");
            while (a.Draw()) {}
            if (j<2) r.Require(a.Recycle(),"seeded recycle");
        }
        r.Require(a.State==Phase::Delivered && a.Now.Plates==6,"seed has solution");
    }
    r.Group(start,"256 seeded orders, repeatability and legal solutions");
}

inline void StampProof(Report& r)
{
    const int start=r.Failed;
    int routes[4]{};
    const char* sequences[4][3]={
        {"MCHMHW","CWCHMH","CWCHHC"},
        {"WWMCHH","WMCHHC","WMCHHW"},
        {"WMCHMH","WWCHMH","WCHCHW"},
        {"WMCHMH","WWCHMH","CHHWWW"}
    };
    for (unsigned seed=0;seed<256;++seed) {
        Run g(seed);
        auto last=Choices(seed,2);
        const int route=2*int(Choices(seed,1)[1]==Card::Water)+int(last[0]==Card::Water || last[1]==Card::Water);
        ++routes[route];
        for (int night=0;night<Nights;++night) {
            std::string target=sequences[route][night];
            const std::string line=Code(g.Line());
            std::string left=target;
            int extra=-1;
            for (int i=0;i<Slots;++i) {
                const auto at=left.find(line[i]);
                if (at==std::string::npos) extra=i;
                else left.erase(at,1);
            }
            if (left.size()!=1 || extra<0) {r.Require(false,"one substitution");break;}
            const int side=Label(g.Current().Choice[0]).Code==left[0]?0:1;
            r.Require(g.Replace(extra,side),"legal seal replacement");
            for (int j=0;j<Slots;++j) {
                for (int k=j+1;k<Slots && Label(g.Line()[j]).Code!=target[j];++k)
                    if (Label(g.Line()[k]).Code==target[j]) g.Exchange(k,j);
            }
            r.Require(Code(g.Line())==target && g.Commit(),"legal seal ordering");
            while (g.Draw()) {}
            r.Require(g.CleanNight(night) && g.Stamps()==night+1,"earned one stamp");
            if (night<2) r.Require(g.Recycle() && !g.Seal(),"no premature award");
        }
        r.Require(g.Seal() && g.Now.Plates==6 && g.Now.Ore==0,"stamp earned");
    }
    for (auto n:routes) r.Require(n>0,"route coverage");
    Run plain;
    plain.Replace(3,0);
    for (int j=0;j<3;++j) {
        plain.Commit();
        while (plain.Draw()) {}
        plain.Recycle();
    }
    r.Require(plain.State==Phase::Delivered && !plain.Seal(),"ordinary delivery does not require seal");
    r.Notes<<"gold routes="<<routes[0]<<"/"<<routes[1]<<"/"<<routes[2]<<"/"<<routes[3]<<" ";
    r.Group(start,"optional gold seal via public moves on 256 seeds");
}
inline void Exhaust(Report& r)
{
    int start=r.Failed, good=0, broken=0, low=0, best=0;
    r.Census << "deck,plates,burns,bad_temp,draws,heat,ore,dry,overflow,outcome\n";
    for (int code=0;code<4096;++code) {
        Run g;
        for (int j=0;j<Slots;++j) g.Edit.Line[j]=Card((code>>(2*j))&3);
        int steps=0;
        do {
            r.Require(g.Commit(), "census commit");
            while (g.Draw()) ++steps;
        } while (g.Recycle());
        const Stock& s=g.Now;
        best=std::max(best,s.Plates);
        if (g.State==Phase::Delivered) ++good;
        else if (g.State==Phase::Shutdown) ++broken;
        else if (g.State==Phase::Incomplete) ++low;
        r.Census << Code(g.Line()) << ',' << s.Plates << ',' << s.Burns << ',' << s.Misfires << ',' << steps
            << ',' << s.Heat << ',' << s.Ore << ',' << s.Dry << ',' << s.Wasted << ','
            << (g.State==Phase::Shutdown ? "shutdown" : g.State==Phase::Delivered ? "delivered" : "short") << '\n';
    }
    r.Require(good==114 && broken==1477 && low==2505 && best==7,"exhaustive counts");
    r.Notes << "4096 lines: delivered=" << good << " shutdown=" << broken << " short=" << low << " peak=" << best << ' ';
    r.Group(start,"fixed-line enumeration");
}
inline void Audit(Report& r, bool negative)
{
    LessonsProof(r,negative);
    EditingProof(r);
    StampProof(r);
    Exhaust(r);
    r.Notes << "checks=" << r.Tested << " failures=" << r.Failed << '\n';
}
}

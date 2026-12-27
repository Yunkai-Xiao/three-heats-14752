#pragma once
#include <array>

namespace Coal {
constexpr int Slots = 6, Nights = 3, Target = 5, MaxOre = 3, HeatLimit = 7;
enum class Card : unsigned char { Coal, Mine, Hammer, Water };
using Deck = std::array<Card, Slots>;
struct Face { char Code; const wchar_t* Name; const wchar_t* Caption; };
inline constexpr Face FaceList[] = {
    {'C', L"加炭", L"炉温 +3"},
    {'M', L"入矿", L"矿 +2   温 +1"},
    {'H', L"锤击", L"温 3–5 出板"},
    {'W', L"水冷", L"炉温 -3"}
};
constexpr const Face& Label(Card c) { return FaceList[static_cast<int>(c)]; }
constexpr Deck Initial = {Card::Coal,Card::Mine,Card::Hammer,Card::Water,Card::Water,Card::Mine};
struct Stock {
    int Heat = 1;
    int Ore = 0;
    int Plates = 0;
    int Burns = 0;
    int Misfires = 0;
    int Dry = 0;
    int Wasted = 0;
    bool operator==(const Stock&) const = default;
};
}

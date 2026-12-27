#pragma once
#include "Furnace.h"
#include "Press.h"

namespace Coal {
enum class Sheet { Table, LessonsMenu, Manual, Journal, SealPage, Leave, Restart };
enum class Noise { None, Card, Undo, Lock, Charcoal, Gravel, Clang, Steam, Scorch, Dull };
enum Key : int { None, One, Two, Three, Four, Five, Six, Q, E, Undo, Restore, Go, Space,
    Left, Right, Back, Clear, Retry, Menu, Guide, Sound, Training, Alternate, StampKey, Book };

inline constexpr Box PlayAt{420,478,440,64}, DailyAt{420,558,210,47}, TrainAt{650,558,210,47},
    HelpAt{1024,13,104,35}, AudioAt{1138,13,106,35}, ExitAt{36,13,96,35},
    SealAt{336,13,129,35}, JournalAt{897,13,113,35}, BackAt{922,91,122,40},
    NextAt{990,604,236,76}, AutoAt{750,611,212,62},
    RewardAt[2]={{49,614,167,65},{228,614,167,65}},
    PrevAt{430,617,116,52}, ResetAt{556,617,120,52},
    YesAt{392,391,231,57}, NoAt{657,391,231,57}, ReturnAt{485,473,310,44},
    AfterAt{430,514,420,63}, AfterLogAt{430,595,201,46}, AfterMenuAt{649,595,201,46};
inline Box OptionAt(int i) { return {262.f,203.f+117*i,756.f,94.f}; }
inline Box JournalTab(int i) { return {247.f+269*i,156.f,247.f,45.f}; }
inline Box Position(int i) { return {62.f+196*i,344,176,222}; }
inline bool IsEnd(Phase state) {
    return state==Phase::Shutdown || state==Phase::Incomplete || state==Phase::Delivered;
}
inline FString KeyString(const Deck& d) {
    FString text;
    for (auto c:d) text.AppendChar(TCHAR(Label(c).Code));
    return text;
}
inline const TCHAR* Word(Event ev) {
    switch (ev) {
        case Event::Heat: return TEXT("添炭");
        case Event::Feed: return TEXT("入矿");
        case Event::Strike: return TEXT("成板");
        case Event::Quench: return TEXT("水冷");
        case Event::Empty: return TEXT("空锤");
        case Event::Cold: return TEXT("冷锤");
        case Event::Hot: return TEXT("过烫");
        case Event::Scorch: return TEXT("过热");
    }
    return TEXT("");
}
inline bool Lost(Event ev) {
    return ev==Event::Empty || ev==Event::Cold || ev==Event::Hot || ev==Event::Scorch;
}
inline FString Explain(const Record& r) {
    switch (r.Effect) {
        case Event::Heat: return TEXT("加炭升温 3 格");
        case Event::Feed: {
            int waste=r.After.Wasted-r.Before.Wasted;
            return waste?FString::Printf(TEXT("矿槽已满，溢出 %d 份"),waste):TEXT("添矿 2 份，升温 1 格");
        }
        case Event::Strike: return TEXT("用 1 份矿，打出 1 块钢板");
        case Event::Quench: return TEXT("水冷降 3 格，最低到 0");
        case Event::Empty: return TEXT("空锤，先入矿再锤击");
        case Event::Cold: return TEXT("低于 3 格，加热后再锤");
        case Event::Hot: return TEXT("高于 5 格，等炉温回落");
        case Event::Scorch: return TEXT("炉温达到 7，烧损并回到 1");
    }
    return {};
}

struct Desk {
    TSharedPtr<const FCompositeFont> Font=Typeface();
    Run Game{};
    Sheet Page=Sheet::Table;
    bool Title=true, Audio=true, Auto=false, Keyboard=false;
    int Selected=-1, Chosen=-1, Focus=0, Review=0, Held=None;
    float GrabX=0, GrabY=0, Clock=0, Wait=0, Pulse=0, NoteTime=0, Rise=0;
    bool Drag=false;
    FString Note;
    Noise Cue=Noise::None;
    unsigned NextSeed=18;
    int Count=0, SceneIndex=0, Segment=0, Age=0;
    FString KeyLog;
    bool Finished=false;
    bool Gallery=false, Driving=false, Movie=false, Valid=true;
    bool HasSelection() const { return Selected>=0 || Chosen>=0; }
    bool Result() const { return IsEnd(Game.State) || Game.State==Phase::NightEnd; }
    int LastLogged() const { return Game.Current().Used ? Game.Index : Game.Index-1; }
    void Deselect() { Selected=Chosen=-1; }
    void Say(const FString& s) { Note=s; NoteTime=2.3f; }
    void Open(Sheet page) { Page=page; Held=None; Drag=false; NoteTime=0; }
    void Start(unsigned seed=17,int lesson=-1) {
        Game=Run(seed,lesson);
        Title=false; Auto=false; Deselect(); Focus=0; Review=0; Pulse=0; Rise=0;
        Open(Sheet::Table); Cue=Noise::Lock;
    }
    void Home() {
        Title=true; Deselect(); Auto=false; Open(Sheet::Table);
        Pulse=0; Cue=Noise::Undo;
    }
    void Use(int slot,int side) {
        if (Game.Replace(slot,side)) {
            Say(FString::Printf(TEXT("第 %d 张换成了%s"),slot+1,Label(Game.Line()[slot]).Name));
            Deselect();
            Focus=slot; Cue=Noise::Lock;
        } else if (Game.Edit.Voucher>=0) {
            Say(TEXT("本炉已换过牌，先撤销或还原"));
        } else Say(TEXT("同种牌不消耗换牌机会"));
    }
    void Pick(int k) {
        if (!Game.Editable()) return;
        if (k==Q || k==E) {
            int side=k==Q?0:1;
            if (Game.Edit.Voucher>=0) { Say(TEXT("本炉已换过牌，先撤销或还原")); return; }
            if (Selected>=0) Use(Selected,side);
            else Chosen=Chosen==side?-1:side;
        } else if (k>=One && k<=Six) {
            int slot=k-One;
            Focus=slot;
            if (Chosen>=0) { Use(slot,Chosen); return; }
            if (Selected<0) Selected=slot;
            else {
                if (Selected!=slot && !Game.Exchange(Selected,slot)) Say(TEXT("两张牌相同，顺序没变"));
                Deselect();
            }
        }
    }
    void Advance() {
        if (!Game.Draw()) return;
        const auto& rec=Game.Current().Steps[Game.Current().Used-1];
        switch (rec.Effect) {
            case Event::Strike: Cue=Noise::Clang;break;
            case Event::Scorch: Cue=Noise::Scorch;break;
            case Event::Heat: Cue=Noise::Charcoal;break;
            case Event::Feed: Cue=Noise::Gravel;break;
            case Event::Quench: Cue=Noise::Steam;break;
            default: Cue=Noise::Dull;break;
        }
        Pulse=.48f;
        if (Game.State!=Phase::Execute) { Auto=false; Rise=.68f; }
    }
    void Metronome(float seconds) {
        Clock+=seconds;
        if (Page!=Sheet::Table || Title) return;
        Pulse=FMath::Max(0.f,Pulse-seconds);
        Rise=FMath::Max(0.f,Rise-seconds);
        NoteTime=FMath::Max(0.f,NoteTime-seconds);
        if (Game.State==Phase::Execute && Auto) {
            Wait-=seconds;
            if (Wait<=0) { Advance(); Wait=.98f; }
        }
    }
    int Hit(float x,float y) const {
        auto on=[&](Box b){return b.Has(x,y);};
        if (Page==Sheet::Restart || Page==Sheet::Leave) {
            if (on(YesAt)) return Go;
            if (on(NoAt)) return Retry;
            if (on(ReturnAt)) return Menu;
            return None;
        }
        if (Page!=Sheet::Table) {
            if (on(BackAt)) return Back;
            if (Page==Sheet::LessonsMenu || Page==Sheet::Journal)
                for (int j=0;j<3;++j)
                    if (on(Page==Sheet::LessonsMenu?OptionAt(j):JournalTab(j))) return One+j;
            return None;
        }
        if (on(HelpAt)) return Guide;
        if (on(AudioAt)) return Sound;
        if (on(ExitAt)) return Back;
        if (Title) {
            if (on(PlayAt)) return Go;
            if (on(DailyAt)) return Alternate;
            if (on(TrainAt)) return Training;
            return None;
        }
        if (on(SealAt) && Game.Lesson<0) return StampKey;
        if (on(JournalAt)) return Book;
        if (Result() && Rise<=0) {
            if (on(AfterAt)) return Go;
            if (on(AfterLogAt)) return Book;
            if (on(AfterMenuAt)) return Menu;
            return None;
        }
        if (Result()) return None;
        if (on(NextAt)) return Go;
        if (Game.Editable()) {
            if (on(PrevAt)) return Undo;
            if (on(ResetAt)) return Restore;
            if (on(RewardAt[0])) return Q;
            if (on(RewardAt[1])) return E;
            for (int j=0;j<Slots;++j) {
                auto b=Position(j);
                b.y-=2; b.h+=12;
                if (on(b)) return One+j;
            }
        }
        if (Game.State==Phase::Execute && on(AutoAt)) return Space;
        return None;
    }
    bool Input(int k) {
        if (k==None) return false;
        Cue=Noise::Card; NoteTime=0;
        if (k==Sound) { Audio=!Audio; return false; }
        if (Page!=Sheet::Table) {
            if (k==Back || k==Clear || (k==Guide && Page==Sheet::Manual)
                    || (k==StampKey && Page==Sheet::SealPage) || (k==Book && Page==Sheet::Journal)) Open(Sheet::Table);
            else if (Page==Sheet::LessonsMenu && k>=One && k<=Three) Start(17,k-One);
            else if (Page==Sheet::Leave || Page==Sheet::Restart) {
                if (k==Go) {
                    if (Page==Sheet::Restart) Start(Game.Seed,Game.Lesson);
                    else Open(Sheet::Table);
                } else if (k==Retry) {
                    if (Page==Sheet::Restart) Open(Sheet::Table);
                    else Start(Game.Seed,Game.Lesson);
                } else if (k==Menu) Home();
            } else if (Page==Sheet::Journal) {
                if (k>=One && k<=Three && k-One<=LastLogged()) Review=k-One;
                if (k==Left || k==Right) Review=FMath::Clamp(Review+(k==Left?-1:1),0,LastLogged());
            }
            return false;
        }
        if (k==Guide) { Open(Sheet::Manual); return false; }
        if (Title) {
            if (k==Go || k==Space) Start();
            if (k==Training) Open(Sheet::LessonsMenu);
            if (k==Alternate) Start(NextSeed++);
            return k==Back;
        }
        if (k==Back || k==Clear) {
            if (HasSelection()) Deselect();
            else if (k==Back) Open(Sheet::Leave);
            return false;
        }
        if (k==StampKey && Game.Lesson<0) { Open(Sheet::SealPage); return false; }
        if (k==Book) {
            if (LastLogged()>=0) { Review=LastLogged(); Open(Sheet::Journal); }
            else Say(TEXT("出牌后才有记录"));
            return false;
        }
        if (k==Retry) {
            if (IsEnd(Game.State)) Start(Game.Seed,Game.Lesson);
            else Open(Sheet::Restart);
            return false;
        }
        if (Result()) {
            if (Rise>0) return false;
            if (k==Menu) { Home(); return false; }
            if (k!=Go) return false;
            if (Game.Recycle()) { Focus=0; Deselect(); Cue=Noise::Lock; }
            else Start(Game.Seed,Game.Lesson);
        } else if (Game.State==Phase::Execute) {
            if (k==Space) { Auto=!Auto; Wait=.12f; }
            else if (k==Go) { Auto=false; Advance(); }
            else if ((k>=One && k<=Restore)) Say(TEXT("牌组已锁定，下一炉才能改牌"));
        } else if (k==Go) {
            if (HasSelection()) { Deselect(); Say(TEXT("已取消选择，请再确认一次")); }
            else { Game.Commit(); Cue=Noise::Lock; Auto=false; }
        } else if (Game.Editable()) {
            if (k==Left || k==Right) Focus=(Focus+(k==Left?-1:1)+Slots)%Slots;
            else if (k==Undo || k==Restore) {
                Deselect();
                const bool ok=k==Undo?Game.Undo():Game.Restore();
                Cue=Noise::Undo;
                Say(ok?(k==Undo?TEXT("已撤销上一步"):TEXT("已还原本炉起始牌组")):TEXT("牌组没有改动"));
            } else Pick(k==Space?Focus+One:k);
        }
        return false;
    }
    bool Pointer(const Press& p,bool down,bool up) {
        const int over=Hit(p.MX,p.MY);
        if (down) {
            Held=over; Drag=false; GrabX=p.MX; GrabY=p.MY;
            Keyboard=false;
        }
        if (Held>=One && Held<=Six && Game.Editable() && !Title && Page==Sheet::Table
            && FMath::Abs(GrabX-p.MX)+FMath::Abs(GrabY-p.MY)>9) Drag=true;
        if (!up) return false;
        int from=Held;
        Held=None;
        if (Drag) {
            Drag=false; Deselect();
            if ((over>=One && over<=Six && over!=from) || over==Q || over==E) {
                Input(from);
                Input(over);
            }
            return false;
        }
        if (from!=None && from==over) return Input(over);
        return false;
    }
};
}

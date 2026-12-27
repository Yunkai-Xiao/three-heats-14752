#pragma once
#include "Desk.h"

namespace Coal {
inline const TCHAR* Photos[] = {
    TEXT("Title"),TEXT("Plan"),TEXT("Choose"),TEXT("Upgrade"),TEXT("Cold"),TEXT("Locked"),
    TEXT("Strike"),TEXT("Carry"),TEXT("LastNight"),TEXT("Delivery"),TEXT("Journal"),
    TEXT("Practice"),TEXT("Short"),TEXT("Damage"),TEXT("Handbook"),TEXT("Pause"),TEXT("Offer"),TEXT("Seal"),TEXT("Perfect"),TEXT("Receipt")
};

inline void Arrange(Desk& d) {
    const int shot=d.SceneIndex;
    d.Game=Run();
    d.Home(); d.Clock=2.0f; d.Audio=true; d.Keyboard=false; d.NoteTime=0;
    const auto key=[&](int k){d.Input(k);};
    const auto night=[&](){
        key(Go);
        for (int i=0;i<6;i++) key(Go);
        d.Metronome(.75f);
    };
    if (shot==0) return;
    if (shot==11 || shot==12 || shot==13) {
        key(Training);
        if (shot==11) return;
        key(shot==12?Two:Three);
        night();
        key(Go);night();
        if (shot==12) {key(Go);night();}
        return;
    }
    key(Go);
    if (shot==1) return;
    if (shot==14) { key(Guide);return; }
    if (shot==15) { key(Back);return; }
    if (shot==17) { key(StampKey);return; }
    if (shot==18 || shot==19) {
        // CMHWWM -> CMHHMW -> WWCHMH -> CHHWWW, with one actual trade each night.
        key(Four);key(Q);key(Five);key(Six);night();
        key(Go);
        key(Two);key(E);key(One);key(Six);key(Three);key(Six);night();
        key(Go);
        key(Five);key(E);key(One);key(Three);key(Two);key(Four);key(Three);key(Six);night();
        if (shot==19) key(StampKey);
        return;
    }
    if (shot==16) { key(Q);return; }
    key(Four);
    if (shot==2) return;
    key(Q);
    if (shot==3) return;
    if (shot==4) { key(Four); key(Five); return; }
    if (shot==5 || shot==6) {
        key(Go);
        if (shot==6) {key(Go); key(Go); key(Go); d.Metronome(.1f);}
        return;
    }
    night();
    if (shot==7) return;
    key(Go); night();
    key(Go);
    if (shot==8) return;
    night();
    if (shot==10) key(Book);
}
inline bool PhotoValid(const Desk& d) {
    const Run& g=d.Game;
    switch (d.SceneIndex) {
        case 0: return d.Title;
        case 1: return g.Editable() && !d.Title && g.Now.Plates==0;
        case 2: return d.Selected==3;
        case 3: return g.Edit.Voucher==0 && g.Line()==Lessons[0];
        case 4: return g.Forecast()[4].Effect==Event::Cold;
        case 5: return g.State==Phase::Execute && g.DrawLeft()==6;
        case 6: return g.Current().Used==3 && g.Now.Plates==1 && d.Pulse>.14f;
        case 7: return g.State==Phase::NightEnd && g.Now.Plates==2;
        case 8: return g.Editable() && g.Index==2 && g.Now.Plates==4;
        case 9: return g.State==Phase::Delivered && g.Now.Plates==6;
        case 10: return d.Page==Sheet::Journal && d.Review==2;
        case 11: return d.Page==Sheet::LessonsMenu;
        case 12: return g.State==Phase::Incomplete && g.Now.Misfires==3;
        case 13: return g.State==Phase::Shutdown && g.Index==1 && g.Now.Burns==2;
        case 14: return d.Page==Sheet::Manual;
        case 15: return d.Page==Sheet::Leave;
        case 16: return d.Chosen==0;
        case 17: return d.Page==Sheet::SealPage;
        case 18: return g.Seal() && d.Page==Sheet::Table;
        case 19: return g.Seal() && d.Page==Sheet::SealPage;
    }
    return false;
}
inline void TakePhoto(Desk& d) {
    if (++d.Count==10) {
        d.Valid &= PhotoValid(d);
        Snap(Photos[d.SceneIndex]);
        UE_LOG(LogTemp,Display,TEXT("FORGE PHOTO %s night=%d played=%d plates=%d damage=%d ok=%d"),
            Photos[d.SceneIndex],d.Game.Index+1,d.Game.Current().Used,d.Game.Now.Plates,d.Game.Now.Burns,d.Valid?1:0);
    }
    if (d.Count>=14 && !FScreenshotRequest::IsScreenshotRequested()) {
        d.Count=0;
        if (++d.SceneIndex>=int(UE_ARRAY_COUNT(Photos))) {
            UE_LOG(LogTemp,Display,TEXT("FORGE GALLERY %s"),d.Valid?TEXT("PASS"):TEXT("FAIL"));
            d.Gallery=false;
            FPlatformMisc::RequestExitWithStatus(false,d.Valid?0:2);
        }
    }
}
}

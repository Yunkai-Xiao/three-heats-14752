#pragma once
#include "Desk.h"

namespace Coal {
// Exercise the same viewport-to-table mapping and press/move/release path as the HUD.
// This is deliberately independent of OS focus and the user's mouse.
inline bool PointerProof(Press& p) {
    Desk d;
    int checks=0,fail=0;
    auto test=[&](bool ok) {
        ++checks;
        if (!ok) { ++fail; UE_LOG(LogTemp,Warning,TEXT("FORGE POINT bad step %d"),checks); }
    };
    auto send=[&](float x,float y,bool down,bool up){
        p.Mouse(FMath::RoundToInt(p.L+x*p.S),FMath::RoundToInt(p.U+y*p.S));
        test(!d.Pointer(p,down,up));
    };
    auto tap=[&](float x,float y){send(x,y,true,false);send(x,y,false,true);};
    auto drag=[&](float x,float y,float tx,float ty){
        send(x,y,true,false);
        send((x+tx)/2,(y+ty)/2,false,false);
        send(tx,ty,false,true);
    };
    tap(640,510);
    test(!d.Title && d.Game.Editable());
    tap(165,458);
    tap(344,455);
    test(KeyString(d.Game.Line())==TEXT("MCHWWM"));
    tap(482,640);
    test(d.Game.Line()==Initial);
    drag(164,421,344,454);
    test(KeyString(d.Game.Line())==TEXT("MCHWWM"));
    tap(624,639);
    test(d.Game.Line()==Initial && d.Game.Edit.Voucher==-1);
    drag(155,447,6,28);
    test(!d.HasSelection() && d.Game.Line()==Initial);
    drag(739,400,123,646);
    test(d.Game.Line()==Lessons[0] && d.Game.Edit.Voucher==0);
    drag(743,459,942,460);
    test(d.Game.Line()==Lessons[1] && d.Game.Forecast()[4].Effect==Event::Cold);
    tap(470,636);
    test(d.Game.Line()==Lessons[0]);
    tap(390,32);
    test(d.Page==Sheet::SealPage);
    tap(997,113);
    test(d.Page==Sheet::Table);
    tap(1099,640);
    test(d.Game.State==Phase::Execute);
    drag(160,453,330,457);
    test(d.Game.Line()==Lessons[0]);
    tap(856,643);
    d.Metronome(.18f);
    tap(856,643);
    d.Metronome(2.f);
    test(d.Game.Current().Used==1 && !d.Auto);
    tap(932,30);
    test(d.Page==Sheet::Journal);
    tap(976,115);
    for (int i=0;i<5;++i) tap(1105,629);
    d.Metronome(1.f);
    test(d.Game.State==Phase::NightEnd && d.Game.Now.Plates==2);
    tap(631,547);
    test(d.Game.Index==1 && d.Game.Editable());
    tap(125,649);
    tap(947,445);
    test(d.Game.Edit.Voucher==0 && KeyString(d.Game.Line())==TEXT("CMHHHM"));
    tap(640,-40);
    test(d.Game.State==Phase::Plan);
    tap(1211,31);
    test(!d.Audio);
    tap(99,33);
    test(d.Page==Sheet::Leave);
    tap(609,486);
    test(d.Title);
    tap(745,582);
    test(d.Page==Sheet::LessonsMenu);
    tap(540,360);
    test(d.Game.Lesson==1 && !d.Game.Editable());
    UE_LOG(LogTemp,Display,TEXT("FORGE POINT width=%d height=%d checks=%d failures=%d"),
        p.Stage->SizeX,p.Stage->SizeY,checks,fail);
    return !fail;
}
}

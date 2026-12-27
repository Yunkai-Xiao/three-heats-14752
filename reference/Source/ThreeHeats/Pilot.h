// In-game controller test. These cues never edit a deck, set inventory or advance a round directly.
namespace Coal {
enum class Expect { Any, Plan, Chosen, Upgraded, Cold, Undone, Locked, Impact, Page1, Page2, Page3,
    First, Second, Won, Hot, Restarted, Short, GuideUp, Stamps, Golden, Home, Alternate, Silent, Loud };
struct Stroke {
    int Key;
    int Hold;
    Expect Check;
};
static TArray<Stroke> Playlist(bool reel) {
    using V=Expect;
    TArray<Stroke> seq;
    auto tap=[&](int key,int frames=17,V v=V::Any) {
        const int ticks=reel?frames:key==Space?42:7;
        seq.Add(Stroke{key,ticks,v});
    };
    auto automatic=[&](V end) {tap(Go,14,V::Locked);tap(Space,183,end);};
    if (!reel) {
        tap(Alternate,17,V::Alternate);tap(Back);tap(Menu,12,V::Home);
        tap(Guide,22,V::GuideUp); tap(Guide);
        tap(Sound,16,V::Silent);tap(Sound,16,V::Loud);
    }
    tap(Go,37,V::Plan);tap(Four,20,V::Chosen);tap(Q,35,V::Upgraded);
    tap(Four,17);tap(Five,35,V::Cold);tap(Undo,34,V::Undone);
    tap(Go,23,V::Locked);
    if (!reel) {tap(One,17,V::Locked);tap(Q,17,V::Locked);}
    tap(Go,22); tap(Go,23); tap(Go,28,V::Impact);
    if (!reel) {tap(Book,24,V::Page1);tap(Book);}
    tap(Go,21);tap(Go,20);tap(Go,52,V::First);
    tap(Go,32);
    if (!reel) {tap(StampKey,18,V::Stamps);tap(StampKey);}
    automatic(V::Second);
    tap(Go,29);
    automatic(V::Won);
    tap(Book,50,V::Page3);tap(Left,34,V::Page2);tap(Book,49,V::Won);
    if (reel) return seq;
    tap(Menu,14,V::Home);
    tap(Training); tap(Three);
    automatic(V::First);tap(Go);automatic(V::Hot);
    tap(Retry,14,V::Restarted);tap(Back);tap(Menu,14,V::Home);
    tap(Training); tap(Two);
    automatic(V::First);tap(Go);automatic(V::Second);tap(Go);automatic(V::Short);
    tap(Menu,14,V::Home);
    tap(Go,13,V::Plan);
    for (int k:{Four,Q,Five,Six}) tap(k);
    automatic(V::First);
    tap(Go);
    for (int k:{Two,E,One,Six,Three,Six}) tap(k);
    automatic(V::Second);tap(Go);
    for (int k:{Five,E,One,Three,Two,Four,Three,Six}) tap(k);
    automatic(V::Golden);
    return seq;
}
static bool Matches(const Desk& d,Expect checkPoint) {
    const auto& g=d.Game;
    using V=Expect;
    switch (checkPoint) {
    case V::Home:return d.Title && d.Page==Sheet::Table;
    case V::Alternate:return g.Seed==18 && !d.Title && g.Editable();
    case V::GuideUp:return d.Page==Sheet::Manual;
    case V::Silent:return !d.Audio;
    case V::Loud:return d.Audio;
    case V::Plan:return !d.Title && g.Editable() && g.Line()==Initial;
    case V::Chosen:return d.Selected==3;
    case V::Undone:case V::Upgraded:return g.Editable() && g.Line()==Lessons[0] && g.Edit.Voucher==0;
    case V::Cold:return g.Line()==Lessons[1] && g.Forecast()[4].Effect==Event::Cold;
    case V::Locked:return g.State==Phase::Execute && !g.Editable() && g.Current().Used==0 && !d.HasSelection();
    case V::Impact:return g.Now.Plates==1 && g.Now.Heat==4 && g.Now.Ore==1 && g.Current().Used==3;
    case V::Page1:case V::Page2:case V::Page3:
        return d.Page==Sheet::Journal && d.Review==int(checkPoint)-int(V::Page1);
    case V::Stamps: return d.Page==Sheet::SealPage;
    case V::First:case V::Second:
        return g.State==Phase::NightEnd && g.Index==(checkPoint==V::First?0:1)
            && g.Current().Used==Slots && d.Rise<=0;
    case V::Won:return g.State==Phase::Delivered && g.Now.Plates==6 && !g.Seal() && d.Page==Sheet::Table;
    case V::Hot:return g.State==Phase::Shutdown && g.Now.Burns==2 && g.Index==1;
    case V::Restarted:return g.Lesson==2 && g.Now==Stock{} && !g.Current().Used && g.Index==0;
    case V::Short:return g.State==Phase::Incomplete && g.Now.Plates==3 && g.Now.Misfires==3;
    case V::Golden:return g.Seal();
    default:return true;
    }
}

static void Pilot(Desk& d,APlayerController* pc,Press& p,UWorld* world) {
    static const TArray<Stroke> playlist=Playlist(d.Movie);
    const bool audio=FParse::Param(FCommandLine::Get(),TEXT("ForgeSound"));
    const int intro=d.Movie?42:10;
    if (d.Count==0) d.KeyLog=TEXT("frame,key,night,drawn,line,heat,ore,plates,damage,stamps,ok\n");
    if (d.Count==3 && audio) UAudioMixerBlueprintLibrary::StartRecordingOutput(world,d.Movie?46.f:12.f);
    auto send=[&](FKey key,bool press){
        pc->InputKey(FInputKeyEventArgs(nullptr,FInputDeviceId::CreateFromInternalId(0),
            key,press?IE_Pressed:IE_Released,press?1.f:0.f,false,FPlatformTime::Cycles64()));
    };
    if (d.Count>=intro && d.Segment<playlist.Num()) {
        const auto& step=playlist[d.Segment];
        const FKey token=Map(step.Key);
        if (d.Movie && d.Age>0 && d.Age<15) {
            auto label=token.GetFName().ToString();
            if (step.Key>=One && step.Key<=Six) label=FString::FromInt(step.Key);
            if (step.Key==Space) label=TEXT("空格");
            p.Frame({756,13,112,35},0x573422,Gold);
            p.T(label,812,30,17,Gold,true,true);
        }
        if (!d.Age) send(token,true);
        if (d.Age==2) send(token,false);
        if (++d.Age==step.Hold) {
            const auto& g=d.Game;
            const bool ok=Matches(d,step.Check);
            d.Valid &= ok;
            d.KeyLog+=FString::Printf(TEXT("%d,%s,%d,%d,%s,%d,%d,%d,%d,%d,%d\n"),d.Count,
                *token.GetFName().ToString(),g.Index+1,g.Current().Used,*KeyString(g.Line()),g.Now.Heat,g.Now.Ore,
                g.Now.Plates,g.Now.Burns,g.Stamps(),int(ok));
            if (!ok || step.Check!=Expect::Any) {
                UE_LOG(LogTemp,Display,TEXT("FORGE KEY i=%d %s night=%d n=%d heat=%d ore=%d plates=%d burns=%d stamps=%d page=%d %s"),
                    d.Segment,*token.GetFName().ToString(),g.Index+1,g.Current().Used,g.Now.Heat,g.Now.Ore,
                    g.Now.Plates,g.Now.Burns,g.Stamps(),int(d.Page),ok?TEXT("PASS"):TEXT("FAIL"));
            }
            d.Age=0;
            ++d.Segment;
        }
    }
    if (d.Movie && !d.Finished && d.Count<2500) Snap(FString::Printf(TEXT("Film/%04d"),d.Count));
    if (d.Segment>=playlist.Num() && !d.Finished) {
        const FString path=FPaths::ProjectSavedDir()/(d.Movie?TEXT("Film.csv"):TEXT("Inputs.csv"));
        const bool wrote=FFileHelper::SaveStringToFile(d.KeyLog,*path,FFileHelper::EEncodingOptions::ForceUTF8WithoutBOM);
        d.Valid=d.Valid && wrote;
        d.Finished=true;
        d.Age=0;
    }
    ++d.Count;
    if (d.Finished) {
        ++d.Age;
        if (d.Age==4 && audio) {
            UAudioMixerBlueprintLibrary::StopRecordingOutput(world,EAudioRecordingExportType::WavFile,
                d.Movie?TEXT("Film"):TEXT("Contacts"),TEXT(""));
        }
        if (d.Age>(audio?128:6) && !FScreenshotRequest::IsScreenshotRequested()) {
            UE_LOG(LogTemp,Display,TEXT("FORGE %s %s"),d.Movie?TEXT("MOVIE"):TEXT("INPUT"),d.Valid?TEXT("PASS"):TEXT("FAIL"));
            d.Driving=false;
            FPlatformMisc::RequestExitWithStatus(false,d.Valid?0:2);
        }
    }
}
}

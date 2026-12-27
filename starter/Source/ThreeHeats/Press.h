#pragma once
#include "CardBook.h"
#include "Engine/Canvas.h"
#include "Engine/Engine.h"
#include "Engine/Texture2D.h"
#include "GameFramework/HUD.h"
#include "ImageUtils.h"
#include "Misc/Paths.h"
#include "UnrealClient.h"
#include "CanvasItem.h"
#include "Fonts/CompositeFont.h"
#include "Fonts/SlateFontInfo.h"

namespace Coal {
using Sheets = TArray<TObjectPtr<UTexture2D>>;
inline bool Load(Sheets& art)
{
    if (!art.Num()) {
        for (auto* n : {TEXT("Coal"),TEXT("Ore"),TEXT("Hammer"),TEXT("Water"),TEXT("Fire"),
                        TEXT("Keeper0"),TEXT("Keeper1"),TEXT("Marks"),TEXT("Workshop")}) {
            FString path=FPaths::ProjectContentDir()/TEXT("Print")/(FString(n)+TEXT(".png"));
            auto* page=FImageUtils::ImportFileAsTexture2D(path);
            if (page) {
                page->Filter=TF_Bilinear;
                page->AddressX=TA_Clamp;
                page->AddressY=TA_Clamp;
                page->UpdateResource();
            } else UE_LOG(LogTemp,Error,TEXT("Missing print %s"),n);
            art.Add(page);
        }
    }
    for (const auto& p : art) if (!p) return false;
    return true;
}
struct Box {
    float x,y,w,h;
    bool Has(float a,float b) const { return a>=x && a<x+w && b>=y && b<y+h; }
    float MidX() const { return x+w*.5f; }
    float MidY() const { return y+h*.5f; }
};
inline TSharedPtr<const FCompositeFont> Typeface()
{
    return MakeShared<FCompositeFont>(FName(TEXT("Foundry")),
        FPaths::EngineContentDir()/TEXT("Slate/Fonts/DroidSansFallback.ttf"),
        EFontHinting::Auto, EFontLoadingPolicy::LazyLoad);
}
inline constexpr int Ink=0x191720, Navy=0x21222e, Bone=0xffebc5, Gold=0xffc362,
    Honey=0xffab4b, Gray=0xc2b6ae, Teal=0x86e6cf, Red=0xff8465, Brass=0xa66b42;
inline FLinearColor Paint(int rgb,float a=1.f) {
    auto c=FLinearColor::FromSRGBColor(FColor((rgb>>16)&255,(rgb>>8)&255,rgb&255));
    c.A=a; return c;
}
struct Press {
    AHUD& Hud;
    UCanvas* Stage;
    Sheets& Art;
    TSharedPtr<const FCompositeFont> Font;
    float S,L,U;
    float MX=-1,MY=-1;
    Press(AHUD& h,UCanvas* c,Sheets& art,const TSharedPtr<const FCompositeFont>& font)
        : Hud(h),Stage(c),Art(art),Font(font) {
        S=FMath::Min(c->SizeX/1280.f,c->SizeY/720.f);
        L=(c->SizeX-1280*S)/2;
        U=(c->SizeY-720*S)/2;
    }
    void Mouse(float px,float py) { MX=(px-L)/S; MY=(py-U)/S; }
    void B(float x,float y,float w,float h,int rgb,float opacity=1) {
        if (w>0 && h>0) Hud.DrawRect(Paint(rgb,opacity),L+x*S,U+y*S,S*w,S*h);
    }
    void Pic(int id,float x,float y,float w,float h,float alpha=1,float degrees=0,
             float u=0,float v=0,float du=1,float dv=1,int tint=0xffffff) {
        Hud.DrawTexture(Art[id],L+x*S,U+y*S,w*S,h*S,u,v,du,dv,Paint(tint,alpha),
            BLEND_Translucent,1,false,degrees,FVector2D(.5,.5));
    }
    void Icon(int i,float x,float y,float w) {
        Pic(7,x-w*.5f,y-w*.3875f,w,w*.775f,1,0,(i%4)*.25f,(i/4)*.5f,.25f,.5f);
    }
    // Anchor text at its vertical midpoint. A narrow repeat pass adds weight to display letters.
    void T(const FString& str,float x,float y,int size,int color=Bone,bool centre=true,bool heavy=false) {
        if (str.IsEmpty()) return;
        const FSlateFontInfo info(Font,FMath::Max(6.f,FMath::RoundToFloat(size*S*.75f)));
        FCanvasTextItem t(FVector2D(FMath::RoundToFloat(L+x*S),FMath::RoundToFloat(U+y*S)),
                          FText::FromString(str),info,Paint(color));
        // Canvas checks a UFont even when glyphs come from the per-item composite face.
        t.Font=UEngine::GetSmallFont();
        t.bCentreX=centre; t.bCentreY=true;
        Stage->DrawItem(t);
        if (heavy) {
            t.Position.X+=FMath::Max(1.f,FMath::RoundToFloat(S*size*.027f));
            Stage->DrawItem(t);
        }
    }
    void Frame(Box a,int bg=Navy,int rim=Brass,float opacity=1) {
        const auto [x,y,w,h]=a;
        B(x+5,y+5,w-10,h,Ink,.78f);
        B(x+4,y,w-8,h,rim); B(x,y+4,w,h-8,rim);
        B(x+5,y+2,w-10,h-4,bg,opacity); B(x+2,y+5,w-4,h-10,bg,opacity);
        B(x+5,y+2,w-10,1,Bone,.15f);
    }
    void Button(Box a,const FString& title,bool main=false,bool enabled=true,int size=19) {
        bool hot=enabled && a.Has(MX,MY);
        int fill=main?(hot?0xffdc84:Gold):(hot?0x543b32:0x282431);
        Frame(a,enabled?fill:0x26232b,hot?Bone:main?0xffdf98:enabled?0xad7950:0x504554);
        T(title,a.MidX(),a.MidY(),size,!enabled?0x95898e:main?Ink:hot?Gold:Bone,true,main);
    }
    void Scene(float t,int heat=1,bool impact=false) {
        B(0,0,1280,720,Ink);
        Pic(8,0,0,1280,720);
        const float h=113.f+heat*5+FMath::Sin(t*7)*4;
        Pic(4,537+FMath::Sin(5*t)*3,232-h,204,h,.58f+heat*.047f);
        for (int i=0;i<30;++i) {
            const float p=FMath::Fmod(t*(.39f+.017f*i)+i*.7253f,1.f);
            const float x=568+(i*53)%143+FMath::Sin(t*3+i)*7;
            B(x,214-p*(133+heat*3),i%2+2,2+i%4,i%3?Gold:Bone,1-p);
        }
        const float bob=FMath::Sin(t*3.4f)*2;
        Pic(impact?6:5,447,145+bob+(impact?4:0),166,124);
        if (impact) for (int i=0;i<10;++i)
            B(524+(i*17)%50,206+(i*13)%39,3+i%2,4,Gold);
    }
    void CardFace(int index,Card card,float x,float y,const FString& result,int col=Bone,float opacity=1) {
        const Face& f=Label(card);
        Pic(int(card),x,y,176,222,opacity);
        T(f.Name,x+88,y+25,21,Bone,true,true);
        T(FString::FromInt(index+1),x+21,y+20,17,Bone,true,true);
        T(FString::Chr(TCHAR(f.Code)),x+155,y+20,15,Gold);
        T(f.Caption,x+88,y+158,18,Ink,true,true);
        T(result,x+88,y+193,17,col);
    }
};
inline void Snap(const FString& name)
{
    const FString path=FPaths::ConvertRelativePathToFull(FPaths::ProjectSavedDir()/(name+TEXT(".png")));
    FScreenshotRequest::RequestScreenshot(path,false,false);
}
}

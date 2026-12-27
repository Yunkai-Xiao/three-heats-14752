#pragma once
#include "Desk.h"

namespace Coal {
struct Layout {
    Press& p;
    const Desk& d;
    const Run& g;

    Layout(Press& press,const Desk& desk):p(press),d(desk),g(d.Game){}
    void Bar() {
        p.B(0,0,1280,57,0x14141d,.94f);
        p.B(0,57,1280,2,0x815238);
        p.Button(ExitAt,d.Title?TEXT("退出 Esc"):TEXT("菜单 Esc"),false,true,16);
        if (!d.Title) {
            p.T(g.Lesson>=0?FString::Printf(TEXT("试炉 %d"),g.Lesson+1):FString::Printf(TEXT("船坞订单  %03u"),g.Seed),156,30,18,Gold,false);
            if (g.Lesson<0) p.Button(SealAt,FString::Printf(TEXT("金印 %d/3  G"),g.Stamps()),g.Seal(),true,16);
            p.T(FString::Printf(TEXT("第 %d 炉   /   共 3 炉"),g.Index+1),640,30,24,Bone,true,true);
            p.Button(JournalAt,TEXT("炉志 Tab"),false,d.LastLogged()>=0,16);
        } else {
            p.T(TEXT("港口夜班   ·   锻造工坊"),640,31,20,Gold);
        }
        p.Button(HelpAt,TEXT("规则 F1"),false,true,16);
        p.Button(AudioAt,d.Audio?TEXT("音效 开 M"):TEXT("音效 关 M"),false,true,16);
    }
    void Start() {
        p.T(TEXT("三 炉 成 器"),643,365,67,Ink,true,true);
        p.T(TEXT("三 炉 成 器"),640,360,67,Gold,true,true);
        p.T(TEXT("天亮前，给船坞送去五块钢板。"),640,429,23,Bone);
        p.Button(PlayAt,TEXT("接下订单    Enter"),true,true,25);
        p.Button(DailyAt,TEXT("换一手牌   N"),false,true,18);
        p.Button(TrainAt,TEXT("试炉练习   T"),false,true,18);
        p.CardFace(0,Card::Coal,26,342,TEXT("加热"));
        p.CardFace(1,Card::Mine,196,399,TEXT("添料"),Teal);
        p.CardFace(2,Card::Hammer,1080,342,TEXT("锻造"),Gold);
        p.CardFace(3,Card::Water,908,399,TEXT("降温"),0x9cd8ff);
        p.T(TEXT("排好六张牌，按顺序开炉。每炉可以替换一张。"),640,670,19,Gray);
    }
    void Order() {
        p.Frame({36,78,305,184});
        p.T(TEXT("船坞要货"),60,105,19,Gold,false,true);
        p.T(FString::Printf(TEXT("钢板  %d / 5"),g.Now.Plates),251,106,23,Teal,true,true);
        for (int i=0;i<5;++i) {
            float x=70+59*i;
            if (g.Now.Plates>i) p.Icon(4,x,148,66);
            else { p.B(x-21,143,42,10,0x544b4e); p.B(x-20,143,40,2,0x998376); }
        }
        p.B(56,174,265,1,0x594241);
        p.Icon(7,76,205,52);
        p.T(FString::Printf(TEXT("烧损 %d / 2"),g.Now.Burns),105,204,20,g.Now.Burns?Red:Bone,false,true);
        p.T(TEXT("累计烧损两次，炉末停机"),57,237,16,Gray,false);
    }
    void Meter() {
        p.Frame({936,78,308,184});
        p.T(FString::Printf(TEXT("炉温  %d"),g.Now.Heat),958,106,21,Gold,false,true);
        p.T(TEXT("3 到 5 格可锤击"),1151,107,17,Teal);
        for (int i=0;i<7;++i) {
            const int col=i<2?0xe9a04b:i<5?Teal:i==5?Honey:Red;
            const bool filled=i<g.Now.Heat;
            const float x=957+39*i;
            p.B(x,133,32,33,col,filled?1:.24f);
            p.B(x,165,32,3,col);
            p.T(FString::FromInt(i+1),x+16,150,16,filled?Ink:Bone,true,true);
        }
        p.B(957,181,267,1,0x594241);
        p.Icon(5,978,213,53);
        p.T(FString::Printf(TEXT("矿量  %d / 3"),g.Now.Ore),1008,211,20,Bone,false,true);
        for (int i=0;i<3;++i) p.B(1139+29*i,202,23,18,i<g.Now.Ore?Teal:0x544b4e);
        p.T(TEXT("达到 7 格会烧损并回到 1"),958,239,16,Gray,false);
    }
    void TopNote(const std::array<Record,Slots>& steps) {
        const auto& actual=g.Current();
        const bool plan=g.State==Phase::Plan;
        if (plan) {
            const Stock& s=steps.back().After;
            int count=s.Plates-g.Now.Plates, damage=s.Burns-g.Now.Burns;
            p.T(g.Lesson<0?TEXT("排牌  /  从左到右"):TEXT("试炉  /  固定顺序"),62,323,18,Gold,false,true);
            p.T(FString::Printf(TEXT("本炉预演     出板 +%d      烧损 +%d"),count,damage),
                640,323,20,damage?Red:Teal,true,true);
            if (g.Index==0) p.T(TEXT("熄火时炉温 -1，余矿留用"),1080,323,17,Bone);
            else {
                const auto& last=g.History[g.Index-1];
                p.T(FString::Printf(TEXT("上炉  溢矿 %d   失锤 %d   烧损 %d"),
                    last.Cooled.Wasted-last.Start.Wasted,last.Cooled.Dry+last.Cooled.Misfires-last.Start.Dry-last.Start.Misfires,
                    last.Cooled.Burns-last.Start.Burns),1071,323,16,Bone);
            }
        } else {
            p.T(FString::Printf(TEXT("待出 %d   /   已弃 %d"),g.DrawLeft(),actual.Used),62,323,18,Gold,false,true);
            if (actual.Used) {
                auto& rec=actual.Steps[actual.Used-1];
                p.T(FString::Printf(TEXT("第 %d 张    %s"),actual.Used,*Explain(rec)),640,323,19,Lost(rec.Effect)?Red:Teal,true,true);
            } else p.T(TEXT("牌组已锁定，按回车开始出牌"),640,323,20,Teal);
            p.T(KeyString(g.Line()),1147,323,17,Gray);
        }
    }
    void Cards() {
        const bool plan=g.State==Phase::Plan;
        const auto row=g.Forecast();
        TopNote(row);
        for (int i=0;i<Slots;++i) {
            auto b=Position(i);
            const auto& r=row[i];
            const bool past=!plan && i<g.Current().Used;
            const bool playing=!plan && (d.Pulse>0?i==g.Current().Used-1:i==g.Current().Used);
            const bool held=d.Drag && d.Held==i+One;
            const bool selected=g.Editable() && (i==d.Selected || held);
            const bool focus=g.Editable() && (d.Keyboard?i==d.Focus:b.Has(p.MX,p.MY));
            int glow=selected?Gold:playing?Teal:focus?Bone:0;
            b.y+=10;
            if (glow) {
                b.y-=selected||playing?11:5;
                p.Frame({b.x-4,b.y-4,b.w+8,b.h+7},Ink,glow);
            }
            FString result;
            const bool display=plan || past;
            if (display) {
                if (r.Effect==Event::Strike) result=TEXT("成板 +1");
                else if (r.Effect==Event::Scorch) result=TEXT("烧损 +1");
                else if (Lost(r.Effect)) result=Word(r.Effect);
                else result=FString::Printf(TEXT("温 %d    矿 %d"),r.After.Heat,r.After.Ore);
            } else result=i==g.Current().Used?TEXT("下一张"):TEXT("待出");
            const int lineColor=!display?Gray:Lost(r.Effect)?0xffc0a0:r.Effect==Event::Strike?Teal:Bone;
            p.CardFace(i,r.Face,b.x,b.y,result,lineColor);
            if (past && !playing) p.B(b.x+4,b.y+4,b.w-8,b.h-10,0x101423,.49f);
            if (held) p.B(b.x+2,b.y+4,b.w-4,b.h-10,Ink,.65f);
            if (selected || playing) p.B(b.x+29,b.y+b.h+4,b.w-58,4,glow);
        }
    }
    void Reward(int j) {
        const auto b=RewardAt[j];
        const bool usable=g.Edit.Voucher<0;
        const bool active=d.Chosen==j;
        const bool hot=usable && b.Has(p.MX,p.MY);
        p.Frame(b,active?0x775433:hot?0x47373a:Navy,active?Gold:hot?Bone:usable?Brass:0x5a4847);
        Card c=g.Current().Choice[j];
        p.Icon(int(c),b.x+39,b.y+32,70);
        p.T(Label(c).Name,b.x+111,b.y+21,19,usable?Bone:Gray,true,true);
        p.T(usable?(j?TEXT("替换 E"):TEXT("替换 Q")):g.Edit.Voucher==j?TEXT("已取"):TEXT("已放弃"),b.x+111,b.y+47,15,usable?Gold:Gray);
    }
    void Footer() {
        p.B(0,585,1280,135,Ink,.92f); p.B(0,585,1280,2,0x82573e);
        if (g.State==Phase::Plan) {
            if (g.Lesson<0) {
                Reward(0); Reward(1);
                p.T(g.Edit.Voucher<0?TEXT("本炉可任选一次替换"):TEXT("本炉已用一次替换"),222,598,15,Gold);
                p.Button(PrevAt,TEXT("撤销 Z"),false,g.CanUndo(),17);
                p.Button(ResetAt,TEXT("还原 X"),false,g.CanUndo(),17);
                const auto f=g.Forecast().back().After;
                p.T(f.Burns>=2?TEXT("这炉会停机"):f.Plates>=Target?TEXT("预计够交货"):TEXT("预计还需"),
                    833,628,19,f.Burns>=2?Red:Bone);
                p.T(f.Burns>=2?TEXT("试试水冷牌"):f.Plates>=Target?TEXT("留意烧损"):FString::Printf(TEXT("%d 块钢板"),Target-f.Plates),
                    833,658,19,Gold,true,true);
            } else {
                p.T(TEXT("试炉练习"),64,620,21,Gold,false,true);
                p.T(TEXT("每炉重复这套牌。观察先水冷和先锤击的差别。"),64,657,20,Bone,false);
            }
            p.Button(NextAt,TEXT("确认开炉   Enter"),true,true,22);
            FString tip=TEXT("点两张牌换位，或直接拖动。选一张旧牌，再点左下角的候选牌替换。");
            if (d.Chosen>=0) tip=TEXT("点击要换掉的旧牌。取消选择按 Esc。");
            if (d.Selected>=0) tip=TEXT("再选一张牌交换位置，或点下方候选牌替换。再次点击可取消。");
            if (g.Edit.Voucher>=0) tip=TEXT("改好的牌组会带到下一炉。你仍可以调整顺序，或撤销这次替换。");
            if (g.Lesson>=0) tip=TEXT("牌面下方是这一步的预演，确认后用回车逐张出牌。");
            p.T(d.NoteTime>0?d.Note:tip,640,700,17,d.NoteTime>0?Gold:Gray);
        } else {
            const int i=g.Current().Used;
            if (i<6) {
                const auto r=g.Forecast()[i];
                p.Icon(int(r.Face),99,645,105);
                p.T(FString::Printf(TEXT("下一张    %s"),Label(r.Face).Name),173,628,21,Gold,false,true);
                p.T(FString::Printf(TEXT("%s    温 %d → %d    矿 %d → %d"),*Explain(r),
                    r.Before.Heat,r.After.Heat,r.Before.Ore,r.After.Ore),173,665,18,Lost(r.Effect)?Red:Bone,false);
            }
            p.Button(AutoAt,d.Auto?TEXT("暂停   空格"):TEXT("连打   空格"));
            p.Button(NextAt,TEXT("出一张    Enter"),true,true,21);
            p.T(d.NoteTime>0?d.Note:TEXT("六张牌全部打完才结算。用 Tab 回看每一步。"),640,700,17,Gray);
        }
        if (d.Drag) {
            auto c=g.Line()[d.Held-One];
            p.Icon(int(c),FMath::Clamp(p.MX,56.f,1224.f),FMath::Clamp(p.MY,52.f,654.f),112);
        }
    }
    void EndSheet() {
        const auto& n=g.Current();
        const Stock& a=n.Start;
        const auto& s=n.Cooled;
        const auto outcome=g.State;
        const bool bad=outcome==Phase::Incomplete || outcome==Phase::Shutdown;
        const bool final=IsEnd(outcome);
        const bool practice=g.Lesson>=0;
        p.B(0,60,1280,660,0x0d0d14,.75f);
        p.Frame({338,84,604,588},Navy,bad?0xbb6640:Brass);
        p.T(FString::Printf(TEXT("第 %d 炉     /     %s"),g.Index+1,*KeyString(g.Line())),640,124,19,Gray);
        const TCHAR* headline=outcome==Phase::Delivered?TEXT("如期交货"):outcome==Phase::Incomplete?TEXT("天亮了，钢板不够"):
            outcome==Phase::Shutdown?TEXT("炉膛烧坏了"):TEXT("这一炉收工了");
        p.T(g.Seal()?TEXT("船匠金印   ·   圆满交货"):headline,640,174,35,bad?Red:Gold,true,true);
        p.Icon(outcome==Phase::Shutdown?7:4,517,239,106);
        p.T(FString::Printf(TEXT("钢板  %d / 5"),s.Plates),677,238,29,Teal,true,true);
        p.B(390,283,500,1,Brass);
        p.T(FString::Printf(TEXT("本炉出板  +%d           烧损  %d / 2"),s.Plates-a.Plates,s.Burns),640,315,21,Bone);
        p.T(FString::Printf(TEXT("空锤 %d     温度不合 %d     溢矿 %d"),s.Dry-a.Dry,s.Misfires-a.Misfires,s.Wasted-a.Wasted),
            640,355,19,Gray);
        p.T(FString::Printf(TEXT("余温 %d → %d     留矿 %d     回收 %d 张"),n.Steps.back().After.Heat,s.Heat,s.Ore,Slots),
            640,393,19,Gray);
        FString note=final?TEXT("炉火熄了，船坞赶上了早潮。"):TEXT("这六张牌和余矿都会带到下一炉。");
        if (bad) {
            note=outcome==Phase::Shutdown?TEXT("翻开炉志，找出把炉温推到 7 的那张牌。"):
                s.Misfires?TEXT("看看失锤前一张牌。能把水冷放晚一点吗？"):
                s.Dry?TEXT("有空锤。试试把入矿移到锤击之前。"):TEXT("试试多换一把锤，增加每炉的产量。");
        } else if (!final && s.Burns) note=TEXT("已有一次烧损，下一炉要留好水冷牌。");
        if (practice && final) note=TEXT("按 Tab 核对每张牌，回标题可换另一套练习。");
        if (g.Seal()) note=TEXT("三炉都换了牌，每炉两块，零损耗，零余矿。");
        p.T(note,640,449,18,bad?Red:Gold);
        if (!practice) p.T(g.CleanNight(g.Index)?TEXT("本炉已盖印    G 查看"):TEXT("本炉未盖印，不影响交货    G 查看"),640,482,16,Gray);
        p.Button(AfterAt,final?TEXT("原牌重试   Enter"):TEXT("回收六张牌，进入下一炉   Enter"),true,true,21);
        p.Button(AfterLogAt,TEXT("翻看炉志   Tab"),false,true,17);
        p.Button(AfterMenuAt,TEXT("返回标题   B"),false,true,17);
    }
    void Overlay() {
        if (d.Page==Sheet::Table) return;
        p.B(0,0,1280,720,0x090914,.82f);
        if (d.Page==Sheet::Restart || d.Page==Sheet::Leave) {
            const bool retry=d.Page==Sheet::Restart;
            p.Frame({319,170,642,386});
            p.T(retry?TEXT("重新接下这笔订单？"):TEXT("暂时停炉"),640,235,33,Gold,true,true);
            p.T(retry?TEXT("进度会清空，发牌顺序和候选牌不变。"):TEXT("保留当前牌组和出牌进度，连打也已暂停。"),640,299,19);
            p.Button(YesAt,retry?TEXT("确认重来  Enter"):TEXT("继续   Enter"),true);
            p.Button(NoAt,retry?TEXT("取消   Esc"):TEXT("原牌重试   R"));
            p.Button(ReturnAt,TEXT("放弃订单，返回标题   B"),false,true,17);
            return;
        }
        p.Frame({210,65,860,584});
        p.Button(BackAt,TEXT("返回 Esc"),false,true,16);
        if (d.Page==Sheet::LessonsMenu) {
            p.T(TEXT("试炉练习"),640,117,31,Gold,true,true);
            p.T(TEXT("同一套六张牌连打三炉。选一行或按 1、2、3。"),640,164,18,Gray);
            const TCHAR* names[]={TEXT("先锤后冷"),TEXT("先冷后锤"),TEXT("连续加炭")};
            const TCHAR* hint[]={TEXT("观察第三、第四张连续成板。"),TEXT("只换两个位置，看看第五张发生什么。"),TEXT("找出第二次烧损发生在哪一炉。")};
            for (int i=0;i<3;++i) {
                Box a=OptionAt(i);
                bool hot=a.Has(p.MX,p.MY);
                p.Frame(a,hot?0x594035:0x302a36,hot?Gold:Brass);
                p.T(FString::FromInt(i+1),306,a.MidY(),26,Gold,true,true);
                p.T(names[i],362,a.y+30,21,Bone,false,true);
                p.T(hint[i],362,a.y+65,17,Gray,false);
                for (int j=0;j<Slots;++j) {
                    Card c=Lessons[i][j];
                    p.Icon(int(c),701+j*55,a.y+35,57);
                    p.T(FString::Chr(TCHAR(Label(c).Code)),701+j*55,a.y+69,16,Gold);
                }
            }
            p.T(TEXT("练习时不能改牌。正式接单后，每炉都能重新排列。"),640,590,18,Bone);
        } else if (d.Page==Sheet::SealPage) {
            p.T(TEXT("船匠金印"),640,115,32,Gold,true,true);
            p.T(TEXT("可选挑战。拿不到金印也可以按原订单交货。"),640,166,19,Bone);
            p.T(TEXT("每炉都换一张牌，正好打出两块钢板。"),640,216,21,Gold,true,true);
            p.T(TEXT("不能烧损、溢矿、空锤或失温。最后一炉结束时还要清空矿槽。"),640,251,18,Bone);
            for (int i=0;i<3;++i) {
                float y=306+i*87;
                auto a=Choices(g.Seed,i);
                const auto& n=g.History[i];
                const bool done=n.Used==6;
                const TCHAR* status=!done?(i==g.Index?TEXT("本炉"):TEXT("未开炉")):
                    g.CleanNight(i)?TEXT("已盖印"):TEXT("未盖印");
                p.B(248,y-26,784,78,i==g.Index?0x433337:0x2b2a35);
                p.T(FString::Printf(TEXT("第 %d 炉"),i+1),324,y+12,21,Bone);
                p.Icon(int(a[0]),419,y+10,76);
                p.Icon(int(a[1]),501,y+10,76);
                p.T(FString::Printf(TEXT("候选   %s   /   %s"),Label(a[0]).Name,Label(a[1]).Name),570,y,18,Gold,false);
                FString line=TEXT("先计划下一炉要换哪张牌");
                if (done) {
                    const auto& u=n.Start; const auto& v=n.Cooled;
                    line=FString::Printf(TEXT("%s    钢板 %d    损耗 %d    余矿 %d"),
                        n.Locked.Voucher>=0?TEXT("已换牌"):TEXT("没换牌"),v.Plates-u.Plates,
                        v.Dry-u.Dry+v.Burns-u.Burns+v.Misfires-u.Misfires+v.Wasted-u.Wasted,v.Ore);
                }
                p.T(line,570,y+30,16,Gray,false);
                p.T(status,944,y+12,21,!done?Gray:g.CleanNight(i)?Teal:Red,true,true);
            }
            p.T(g.Seal()?TEXT("三炉全满，金印到手。"):TEXT("炉次之间会保留余温和余矿。返回牌桌后用 Tab 复盘。"),640,598,17,Gold);
        } else if (d.Page==Sheet::Manual) {
            p.T(TEXT("工坊手册"),640,116,30,Gold,true,true);
            p.T(TEXT("三炉，每炉六张。第三炉结束至少交五块钢板，且烧损少于两次。"),640,167,20,Bone);
            const TCHAR* descriptions[]={TEXT("加炭升温 3 格。到达或超过 7 会立刻记一次烧损，温度重置为 1。"),
                TEXT("加矿 2 份，升温 1 格。最多存 3 份，溢出的矿会丢掉。"),
                TEXT("有矿且温度是 3、4 或 5，才出一块钢板，消耗 1 份矿、降温 1 格。"),
                TEXT("降温 3 格，最低降到 0。太早水冷会让下一锤的温度不够。")};
            for (int i=0;i<4;++i) {
                int y=224+i*62;
                p.Icon(i,282,y,69);
                p.T(Label(Card(i)).Name,353,y,19,Gold,true,true);
                p.T(descriptions[i],405,y,17,Bone,false);
            }
            p.B(249,451,782,1,Brass);
            p.T(TEXT("每炉可换一张牌，调序不限。结算时再降温 1 格，余矿和六张牌一起带走。"),640,482,18,Teal);
            p.T(TEXT("点两张牌或拖动换位，也可按 1–6。选好位置按 Q 或 E 取候选牌，Z 撤销。"),640,526,17,Bone);
            p.T(TEXT("回车锁定、出牌和进入下一炉。空格切换连打。烧损满两次会在本炉结束后停机。"),640,564,17,Bone);
            p.T(TEXT("G 金印挑战     Tab 炉志     R 重试     M 音效     Esc 取消或暂停"),640,610,18,Gold);
        } else if (d.Page==Sheet::Journal) {
            const auto& entry=g.History[d.Review];
            p.T(TEXT("炉志   /   逐牌复盘"),640,110,29,Gold,true,true);
            for (int i=0;i<3;++i) {
                p.Button(JournalTab(i),FString::Printf(TEXT("第 %d 炉"),i+1),i==d.Review,i<=d.LastLogged(),18);
            }
            const int cols[]={265,346,451,561,655,747,916};
            const TCHAR* heads[]={TEXT("顺位"),TEXT("牌名"),TEXT("炉温"),TEXT("矿量"),TEXT("钢板"),TEXT("烧损"),TEXT("结果")};
            for (int i=0;i<7;++i) p.T(heads[i],cols[i],231,17,Gray);
            for (int i=0;i<entry.Used;++i) {
                const auto& r=entry.Steps[i];
                const int y=274+46*i;
                if (!(i%2)) p.B(233,y-20,814,40,0x312d38);
                p.T(FString::FromInt(i+1),cols[0],y,18,Gold);
                p.T(Label(r.Face).Name,cols[1],y,18,Bone);
                int col=Lost(r.Effect)?Red:r.Effect==Event::Strike?Teal:Bone;
                p.T(FString::Printf(TEXT("%d → %d"),r.Before.Heat,r.After.Heat),cols[2],y,18,col);
                p.T(FString::Printf(TEXT("%d → %d"),r.Before.Ore,r.After.Ore),cols[3],y,18,Bone);
                p.T(FString::FromInt(r.After.Plates),cols[4],y,18,Bone);
                p.T(FString::FromInt(r.After.Burns),cols[5],y,18,Bone);
                p.T(Explain(r),cols[6],y,15,col);
            }
            FString s=entry.Used==6?FString::Printf(TEXT("关炉后     余温 %d      留矿 %d      累计钢板 %d"),
                entry.Cooled.Heat,entry.Cooled.Ore,entry.Cooled.Plates):TEXT("仍在出牌，尚未关炉");
            p.T(s,640,562,20,Gold);
            p.T(TEXT("用左右键切换炉次。钢板和烧损列是打出该牌后的累计值。"),640,606,16,Gray);
        }
    }
    void Render() {
        int heat=1;
        if (!d.Title) heat=g.Now.Heat;
        bool hit=!d.Title && d.Pulse>.14f && g.Current().Used>0
              && g.Current().Steps[g.Current().Used-1].Face==Card::Hammer;
        p.Scene(d.Clock,heat,hit);
        if (hit) {
            for (int i=0;i<12;++i) {
                float t=.49f-d.Pulse;
                float h=210-(180+39*(i%4))*t+530*t*t;
                p.B(570+((i*97)%241-120)*t,h,4,8,i%2?Gold:Bone);
            }
        }
        Bar();
        if (d.Title) Start();
        else {
            Order(); Meter(); Cards(); Footer();
            if (d.Result() && d.Rise<=0) EndSheet();
        }
        if (d.Page!=Sheet::Table) {
            p.MX=PointerX; p.MY=PointerY;
            Overlay();
        }
    }
    float PointerX=-1,PointerY=-1;
    void PaintDesk() {
        PointerX=p.MX;
        PointerY=p.MY;
        if (d.Page!=Sheet::Table) p.MX=p.MY=-1;
        Render();
    }
};
}

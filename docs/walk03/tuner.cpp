// WALK03 companion tuner. Standard Windows controls, no external runtime.
// SPDX-License-Identifier: GPL-2.0-or-later
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <shellapi.h>
#include <filesystem>
#include <cwchar>
#include <fstream>
#include <string>
#include "walk03_config.h"

namespace {
constexpr int enable_id=100,npc_id=101,reset_id=102,reload_id=103,open_id=104,apply_id=105,edit_id=200;
HWND enabled,npcs,edits[8][3],status;
HINSTANCE instance;
HFONT font;
walk03::Settings settings;
bool filling=false;
void text(HWND h,const wchar_t* t){SetWindowTextW(h,t);}
HWND widget(HWND parent,const wchar_t* cls,const wchar_t* label,DWORD style,int x,int y,int w,int h,int id=0,DWORD ex=0){
    HWND ctl=CreateWindowExW(ex,cls,label,WS_CHILD|WS_VISIBLE|style,x,y,w,h,parent,reinterpret_cast<HMENU>(static_cast<INT_PTR>(id)),instance,nullptr);
    SendMessageW(ctl,WM_SETFONT,reinterpret_cast<WPARAM>(font),TRUE);return ctl;
}
void fill(){
    filling=true;
    SendMessageW(enabled,BM_SETCHECK,settings.enabled?BST_CHECKED:BST_UNCHECKED,0);
    SendMessageW(npcs,BM_SETCHECK,settings.npcs?BST_CHECKED:BST_UNCHECKED,0);
    for(int i=0;i<8;++i)for(int j=0;j<3;++j){
        wchar_t b[32];swprintf(b,32,L"%.8g",settings.rates[i][j]);text(edits[i][j],b);
    }
    filling=false;
}
bool collect(walk03::Settings& next){
    next=settings;
    next.enabled=SendMessageW(enabled,BM_GETCHECK,0,0)==BST_CHECKED;
    next.npcs=SendMessageW(npcs,BM_GETCHECK,0,0)==BST_CHECKED;
    for(int i=0;i<8;++i)for(int j=0;j<3;++j){
        wchar_t b[64];GetWindowTextW(edits[i][j],b,64);wchar_t* end=nullptr;
        const double v=wcstod(b,&end);
        if(end==b||*end||!std::isfinite(v)||v<.25||v>20.0){text(status,L"Enter a rate from 0.25 to 20 in every box.");return false;}
        // Don't perturb an unedited value through display rounding.
        if(std::abs(v-settings.rates[i][j])>1e-7)next.rates[i][j]=v;
    }
    return true;
}
bool save(bool reload=false){
    walk03::Settings next;if(!collect(next))return false;
    if(reload)++next.reload;
    const std::string data=walk03::serialize(next);
    {std::ofstream f("walk03/settings.tmp",std::ios::binary|std::ios::trunc);f<<data;
     if(!f){text(status,L"Cannot write walk03/settings.tmp.");return false;}}
    if(!MoveFileExW(L"walk03\\settings.tmp",L"walk03\\settings.ini",MOVEFILE_REPLACE_EXISTING|MOVEFILE_WRITE_THROUGH)){
        text(status,L"Cannot replace settings.ini. Check folder permissions.");return false;
    }
    settings=next;
    text(status,reload?L"Graphics reload requested. Return to Exult.":L"Saved. Changes go live in Exult on its next movement.");
    return true;
}
LRESULT CALLBACK wndproc(HWND h,UINT msg,WPARAM wp,LPARAM lp){
    switch(msg){
    case WM_CREATE:
        font=static_cast<HFONT>(GetStockObject(DEFAULT_GUI_FONT));
        enabled=widget(h,L"BUTTON",L"Enable enhanced walking",BS_AUTOCHECKBOX|WS_TABSTOP,18,16,240,24,enable_id);
        npcs=widget(h,L"BUTTON",L"Animate compatible NPCs",BS_AUTOCHECKBOX|WS_TABSTOP,270,16,235,24,npc_id);
        widget(h,L"STATIC",L"Game speed",SS_LEFT,22,57,100,22);
        widget(h,L"STATIC",L"Slow",SS_CENTER,145,57,100,22);
        widget(h,L"STATIC",L"Medium",SS_CENTER,260,57,100,22);
        widget(h,L"STATIC",L"Fast",SS_CENTER,375,57,100,22);
        for(int i=0;i<8;++i){
            int y=82+i*33;wchar_t label[32];swprintf(label,32,L"%d FPS",walk03::game_rates[i]);
            widget(h,L"STATIC",label,SS_LEFT,27,y+5,95,22);
            for(int j=0;j<3;++j){
                edits[i][j]=widget(h,L"EDIT",L"",WS_TABSTOP|ES_AUTOHSCROLL|ES_CENTER,145+j*115,y,100,26,edit_id+i*3+j,WS_EX_CLIENTEDGE);
                SendMessageW(edits[i][j],EM_SETLIMITTEXT,16,0);
            }
        }
        widget(h,L"STATIC",L"Rates are visual poses/second at the corresponding movement speed.",SS_LEFT,18,355,480,20);
        widget(h,L"STATIC",L"Defaults match WALK02. Movement timing is never edited.",SS_LEFT,18,378,480,20);
        widget(h,L"BUTTON",L"Reset defaults",WS_TABSTOP,18,410,112,32,reset_id);
        widget(h,L"BUTTON",L"Reload graphics",WS_TABSTOP,140,410,112,32,reload_id);
        widget(h,L"BUTTON",L"Open party folder",WS_TABSTOP,262,410,118,32,open_id);
        widget(h,L"BUTTON",L"Apply",WS_TABSTOP|BS_DEFPUSHBUTTON,390,410,105,32,apply_id);
        status=widget(h,L"STATIC",L"",SS_LEFT,18,454,480,38);
        fill();text(status,L"Edit any rate; changes save automatically. Exult reloads them live.");
        return 0;
    case WM_COMMAND:{
        const int id=LOWORD(wp), code=HIWORD(wp);
        if(filling)return 0;
        if(id>=edit_id&&id<edit_id+24&&code==EN_CHANGE){SetTimer(h,1,350,nullptr);return 0;}
        if(code!=BN_CLICKED)break;
        KillTimer(h,1);
        if(id==enable_id||id==npc_id||id==apply_id)save();
        else if(id==reload_id)save(true);
        else if(id==reset_id){unsigned rev=settings.reload;settings=walk03::Settings{};settings.reload=rev;fill();save();}
        else if(id==open_id)ShellExecuteW(h,L"open",L"walk03\\party",nullptr,nullptr,SW_SHOWNORMAL);
        return 0;
    }
    case WM_TIMER:KillTimer(h,1);save();return 0;
    case WM_CLOSE:KillTimer(h,1);if(save())DestroyWindow(h);else if(MessageBoxW(h,L"Close without saving invalid edits?",L"WALK03",MB_YESNO|MB_ICONQUESTION)==IDYES)DestroyWindow(h);return 0;
    case WM_DESTROY:PostQuitMessage(0);return 0;
    default:break;
    }
    return DefWindowProcW(h,msg,wp,lp);
}
}
int WINAPI wWinMain(HINSTANCE h,HINSTANCE,LPWSTR,int show){
    instance=h;wchar_t path[32768];DWORD len=GetModuleFileNameW(nullptr,path,32768);
    if(!len||len>=32768||!SetCurrentDirectoryW(std::filesystem::path(path).parent_path().c_str()))return 1;
    if(!std::filesystem::exists("walk03")){
        MessageBoxW(nullptr,L"Place this tuner next to Exult_GLIDE_WALK03.exe and the walk03 folder.",L"WALK03",MB_OK|MB_ICONERROR);return 1;}
    walk03::parse(walk03::read_text("walk03/settings.ini"),settings);
    WNDCLASSW wc{};wc.lpfnWndProc=wndproc;wc.hInstance=h;wc.hCursor=LoadCursor(nullptr,IDC_ARROW);wc.hbrBackground=reinterpret_cast<HBRUSH>(COLOR_BTNFACE+1);wc.lpszClassName=L"ExultWalk03Tuner";
    if(!RegisterClassW(&wc))return 1;
    RECT r{0,0,514,500};DWORD style=WS_OVERLAPPED|WS_CAPTION|WS_SYSMENU|WS_MINIMIZEBOX;
    AdjustWindowRect(&r,style,FALSE);
    HWND w=CreateWindowW(wc.lpszClassName,L"GLIDE WALK03 - Animation Tuner",style,CW_USEDEFAULT,CW_USEDEFAULT,r.right-r.left,r.bottom-r.top,nullptr,nullptr,h,nullptr);
    if(!w)return 1;ShowWindow(w,show);UpdateWindow(w);
    MSG msg;while(GetMessageW(&msg,nullptr,0,0)>0){if(!IsDialogMessageW(w,&msg)){TranslateMessage(&msg);DispatchMessageW(&msg);}}return 0;
}

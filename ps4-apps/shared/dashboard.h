#pragma once
#include <SDL2/SDL.h>
#include <stdint.h>
static const uint8_t font5x7[36][7] = {
{14,17,17,31,17,17,17},{30,17,17,30,17,17,30},{14,17,16,16,16,17,14},{30,17,17,17,17,17,30},{31,16,16,30,16,16,31},{31,16,16,30,16,16,16},{14,17,16,23,17,17,15},{17,17,17,31,17,17,17},{14,4,4,4,4,4,14},{7,2,2,2,18,18,12},{17,18,20,24,20,18,17},{16,16,16,16,16,16,31},{17,27,21,21,17,17,17},{17,25,21,19,17,17,17},{14,17,17,17,17,17,14},{30,17,17,30,16,16,16},{14,17,17,17,21,18,13},{30,17,17,30,20,18,17},{15,16,16,14,1,1,30},{31,4,4,4,4,4,4},{17,17,17,17,17,17,14},{17,17,17,17,17,10,4},{17,17,17,21,21,21,10},{17,17,10,4,10,17,17},{17,17,10,4,4,4,4},{31,1,2,4,8,16,31},
{14,17,19,21,25,17,14},{4,12,4,4,4,4,14},{14,17,1,2,4,8,31},{30,1,1,14,1,1,30},{2,6,10,18,31,2,2},{31,16,16,30,1,1,30},{14,16,16,30,17,17,14},{31,1,2,4,8,8,8},{14,17,17,14,17,17,14},{14,17,17,15,1,1,14}
};
static int font_index(char c){if(c>='A'&&c<='Z')return c-'A';if(c>='0'&&c<='9')return 26+c-'0';return -1;}
static void draw_text(SDL_Renderer*r,int x,int y,const char*s,int z,SDL_Color c){
 SDL_SetRenderDrawColor(r,c.r,c.g,c.b,c.a);
 for(;*s;s++,x+=6*z){int g=font_index(*s);if(g<0)continue;for(int yy=0;yy<7;yy++)for(int xx=0;xx<5;xx++)if(font5x7[g][yy]&(1u<<(4-xx))){SDL_Rect p={x+xx*z,y+yy*z,z,z};SDL_RenderFillRect(r,&p);}}
}
static void fill_box(SDL_Renderer*r,int x,int y,int w,int h,SDL_Color c){SDL_Rect q={x,y,w,h};SDL_SetRenderDrawColor(r,c.r,c.g,c.b,c.a);SDL_RenderFillRect(r,&q);}
static int run_menu(const char*title,const char*subtitle,const char*const*items,const char*const*notes,int n){
 if(SDL_Init(SDL_INIT_VIDEO|SDL_INIT_GAMECONTROLLER)!=0)return 1;
 SDL_Window*w=SDL_CreateWindow(title,0,0,1280,720,SDL_WINDOW_FULLSCREEN);
 if(!w){SDL_Quit();return 2;}
 SDL_Renderer*r=SDL_CreateRenderer(w,-1,SDL_RENDERER_ACCELERATED|SDL_RENDERER_PRESENTVSYNC);
 if(!r)r=SDL_CreateRenderer(w,-1,0);
 if(!r){SDL_DestroyWindow(w);SDL_Quit();return 3;}
 SDL_GameController*pad=NULL;for(int i=0;i<SDL_NumJoysticks();i++)if(SDL_IsGameController(i)){pad=SDL_GameControllerOpen(i);if(pad)break;}
 int selected=0,active=1;
 while(active){SDL_Event e;while(SDL_PollEvent(&e)){
 if(e.type==SDL_QUIT)active=0;
 if(e.type==SDL_KEYDOWN){if(e.key.keysym.sym==SDLK_ESCAPE||e.key.keysym.sym==SDLK_q)active=0;if(e.key.keysym.sym==SDLK_DOWN)selected=(selected+1)%n;if(e.key.keysym.sym==SDLK_UP)selected=(selected+n-1)%n;}
 if(e.type==SDL_CONTROLLERBUTTONDOWN){if(e.cbutton.button==SDL_CONTROLLER_BUTTON_START||e.cbutton.button==SDL_CONTROLLER_BUTTON_B)active=0;if(e.cbutton.button==SDL_CONTROLLER_BUTTON_DPAD_DOWN)selected=(selected+1)%n;if(e.cbutton.button==SDL_CONTROLLER_BUTTON_DPAD_UP)selected=(selected+n-1)%n;}
 }
 SDL_SetRenderDrawColor(r,8,13,25,255);SDL_RenderClear(r);fill_box(r,0,0,1280,112,(SDL_Color){15,27,49,255});fill_box(r,36,34,8,48,(SDL_Color){38,190,255,255});
 draw_text(r,66,30,title,5,(SDL_Color){242,248,255,255});draw_text(r,68,78,subtitle,2,(SDL_Color){118,178,210,255});
 fill_box(r,40,142,520,500,(SDL_Color){17,27,44,255});fill_box(r,586,142,654,500,(SDL_Color){17,27,44,255});draw_text(r,70,168,"MAIN MENU",3,(SDL_Color){90,195,245,255});
 for(int i=0;i<n;i++){int yy=222+i*82;if(i==selected)fill_box(r,60,yy-12,480,62,(SDL_Color){28,77,112,255});draw_text(r,82,yy,items[i],3,i==selected?(SDL_Color){255,255,255,255}:(SDL_Color){165,190,210,255});}
 draw_text(r,620,168,"SELECTED",3,(SDL_Color){90,195,245,255});draw_text(r,620,224,items[selected],4,(SDL_Color){245,249,255,255});
 const char*d=notes[selected];int line=0;while(*d&&line<8){char b[40];int k=0;while(*d&&*d!='\n'&&k<39)b[k++]=*d++;b[k]=0;if(*d=='\n')d++;draw_text(r,620,300+line*34,b,2,(SDL_Color){175,198,216,255});line++;}
 fill_box(r,40,660,1200,2,(SDL_Color){40,76,103,255});draw_text(r,50,680,"DPAD NAVIGATE  CIRCLE OR START EXIT",2,(SDL_Color){116,151,176,255});SDL_RenderPresent(r);SDL_Delay(16);
 }
 if(pad)SDL_GameControllerClose(pad);SDL_DestroyRenderer(r);SDL_DestroyWindow(w);SDL_Quit();return 0;
}
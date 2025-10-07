
/* Copyright (c) 2015, 8bit-meiko.nl
**  
** Permission to use, copy, modify, and/or distribute this software for  
** any purpose with or without fee is hereby granted, provided that the  
** above copyright notice and this permission notice appear in all copies.  
**  
** THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL  
** WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED  
** WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR  
** BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES  
** OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS,  
** WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION,  
** ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS  
** SOFTWARE.  
*/
#include "Platform.h"

ROMSTRING(S_VFormat2);
const char S_VFormat2[] = "%d";
	
class _2Kstate
{
public:
	int TileW;
	int TileH;
	u16 board[4][4];
	int score;
	void init() {
		for (int i = 0; i < 4; i++) {
			board[0][i] = 0;
			board[1][i] = 0;
			board[2][i] = 0;
			board[3][i] = 0;
		}
		
	#ifndef SIMULATOR
		u8 y1 = RandomBits(3);
		u8 y2 = RandomBits(3);
		u8 y3 = RandomBits(3);
	#else
		u8 y1 = rand()%4;
		u8 y2 = rand()%4;
		u8 y3 = rand()%4;
	#endif
		board[1][y1] = 2;
		board[2][y2] = 2;
		board[3][y3] = 2;
		TileW = 40;
		TileH = 50;
		Graphics.Clear(0x0000);
		draw_buttons();
		score = 0;
		RedrawScore(score);
		draw_tiles();
	}
	
	bool gameover() {
		for (int i = 0; i <4; i++) {
			for (int j = 0; j <4; j++) {
				if (board[i][j] == 0) {
					return false; //if there's still a empty tile
				}
				if (i < 3) {
					if (board[i][j] == board[i+1][j]) {
						return false; // These two tiles can be merged
					}
					if (board[i+1][j] == board[i][j]) {
						return false; // These two tiles can be merged
					}
				}
				if (j < 3) {
					if (board[i][j+1] == board[i][j]) {
						return false; // These two tiles can be merged
					}
					if (board[i][j] == board[i][j+1]) {
						return false; // These two tiles can be merged
					}
				}
			}
		}
		return true;
	}
	
	
	void draw_buttons() {
		Graphics.Rectangle(50,270,140,50,GRAY(200));
		Graphics.Rectangle(50,0,140,50,GRAY(200));
		Graphics.Rectangle(0,50,40,220,GRAY(200));
		Graphics.Rectangle(200,50,40,220,GRAY(200));
	}
	void win(){
	
	}
	void draw_tiles() {
		int x = 40;
		int y = 60;
		for (int i = 0; i < 4; i++) {
			x = 40;
			//each row
			for (int j = 0; j < 4; j++) {
				//each col
				DrawTile(x,y,board[i][j]);
				x+=TileW;
			}
			y+=TileH;
		}
	}
	
	void DrawTile(int x, int y, int value)
	{
		if (value == 2) {
			Graphics.Rectangle(x,y,TileW,TileH,GRAY(50));
			Graphics.DrawString("2",x+16,y+20,GRAY(255));
		} else if (value == 4) {
			Graphics.Rectangle(x,y,TileW,TileH,GRAY(70));
			Graphics.DrawString("4",x+16,y+20,GRAY(255));
		} else if (value == 8) {
			Graphics.Rectangle(x,y,TileW,TileH,GRAY(90));
			Graphics.DrawString("8",x+16,y+20,GRAY(255));
		} else if (value == 16) {
			Graphics.Rectangle(x,y,TileW,TileH,GRAY(110));
			Graphics.DrawString("16",x+14,y+20,GRAY(255));
		} else if (value == 32) {
			Graphics.Rectangle(x,y,TileW,TileH,GRAY(130));
			Graphics.DrawString("32",x+14,y+20,GRAY(255));
		} else if (value == 64) {
			Graphics.Rectangle(x,y,TileW,TileH,GRAY(150));
			Graphics.DrawString("64",x+14,y+20,GRAY(255));
		} else if (value == 128) {
			Graphics.Rectangle(x,y,TileW,TileH,GRAY(170));
			Graphics.DrawString("128",x+10,y+20,GRAY(255));
		} else if (value == 256) {
			Graphics.Rectangle(x,y,TileW,TileH,GRAY(190));
			Graphics.DrawString("256",x+10,y+20,GRAY(0));
		} else if (value == 512) {
			Graphics.Rectangle(x,y,TileW,TileH,GRAY(210));
			Graphics.DrawString("512",x+10,y+20,GRAY(0));
		} else if (value == 1024) {
			Graphics.Rectangle(x,y,TileW,TileH,GRAY(230));
			Graphics.DrawString("1024",x+6,y+20,GRAY(0));
		} else if (value == 2048) {	
			Graphics.Rectangle(x,y,TileW,TileH,TOCOLOR(0,200,0));
			win();
		} else if (value == 0) {
			Graphics.Rectangle(x,y,TileW,TileH,TOCOLOR(0,0,100));
		} else {
			Graphics.Rectangle(x,y,TileW,TileH,TOCOLOR(200,0,0));
			Graphics.DrawString("?",x+16,y+20,GRAY(255));
		}
	}
	void CreateNewTile() {
		for (int i=0; i<16; i++) {
	#ifndef SIMULATOR
		u8 x = RandomBits(3);
		u8 y = RandomBits(3);
	#else
		u8 x = rand()%4;
		u8 y = rand()%4;
	#endif
			if (board[x][y] ==0) {
				board[x][y] = 2;
				break;
			}
		}
	}
	
	void RedrawScore(int score)
	{
		Graphics.Rectangle(0,16,50,20,GRAY(0));
		char str[16];
		INT_STR(str,score);
		Graphics.DrawString("Score:",10,4,GRAY(255));
		Graphics.DrawString(str,10,18,GRAY(255));
	}
	void INT_STR(char* out, int in)
	{
		sprintf_P(out,S_VFormat2,in);
	}
	
	void moveTilesUp() {
		u8 ATTEMPT = 0;
		for (ATTEMPT;ATTEMPT<16;ATTEMPT++){
			for (int j = 0; j<4; j++){
				for (int i = 0;i<4;i++) {
					if (board[j][i] == 0) {
						//it's empty
						if (j < 3) {
							board[j][i] = board[j+1][i];
							board[j+1][i] = 0;
						}
					} else {
						//it's not empty						
						if (j < 3) {
							if (board[j][i] == board[j+1][i]) {
								//if values of these 2 match!
								if ((board[j][i] > 0) && (board[j+1][i] > 0)){
									//just to make sure we don't add 2 times a zero :P
									board[j][i]+=board[j][i];
									board[j+1][i] = 0;
									score += board[j][i];
								}	
							}
						}
					}
				}
			}
		}
	}
	void moveTilesDown() {
		u8 ATTEMPT = 0;
		for (ATTEMPT;ATTEMPT<16;ATTEMPT++){
			for (int j = 0; j<3; j++){
				for (int i = 0;i<4;i++) {
					if (board[j+1][i] == 0) {
						//if (j <3){
							//it's empty
							board[j+1][i] = board[j][i];
							board[j][i] = 0;
						//}
					} else {
						//if (j <3) {
							//it's not empty
							if (board[j+1][i] == board[j][i]) {
								//if values of these 2 match!
								if ((board[j][i] > 0) && (board[j+1][i] > 0)){
									//just to make sure we don't add 2 times a zero :P
									board[j+1][i]+=board[j+1][i];
									board[j][i] = 0;
									score += board[j+1][i];
								}	
							}
						//}
					}
				}
			}
		}
	}
	
	void moveTilesLeft() {
		u8 ATTEMPT = 0;
		for (ATTEMPT;ATTEMPT<16;ATTEMPT++){
			for (int j = 0; j<4; j++){
				for (int i = 0;i<4;i++) {
					if (board[j][i] == 0) {
						//it's empty
						if (i < 3) {
							board[j][i] = board[j][i+1];
							board[j][i+1] = 0;
						}
					} else {
						//it's not empty
						if (i < 3) {
							if (board[j][i] == board[j][i+1]) {
								//if values of these 2 match!
								if ((board[j][i] > 0) && (board[j][i+1] > 0)){
									//just to make sure we don't add 2 times a zero :P
									board[j][i]+=board[j][i+1];
									board[j][i+1] = 0;
									score += board[j][i];	
								}	
							}
						}
					}
				}
			}
		}
	}
	void moveTilesRight() {
		u8 ATTEMPT = 0;
		for (ATTEMPT;ATTEMPT<16;ATTEMPT++){
			for (int j = 0; j<4; j++){
				for (int i = 0;i<3;i++) {
					if (board[j][i+1] == 0) {
						//it's empty
							board[j][i+1] = board[j][i];
							board[j][i] = 0;
					} else {
						//it's not empty
						if (board[j][i] == board[j][i+1]) {
							//if values of these 2 match!
							if ((board[j][i] > 0) && (board[j][i+1] > 0)){
								//just to make sure we don't add 2 times a zero :P
								board[j][i+1]+=board[j][i];
								board[j][i] = 0;
								score += board[j][i+1];	
							}	
						}
					}
				}
			}
		}
	}
	
	int OnEvent(Event* e)
	{
		switch (e->Type)
		{
			case Event::OpenApp:
				init();
				break;

			case Event::TouchDown:
				if (gameover()) {
					Graphics.Clear(0x0000);
				} else {
					if ((e->Touch->y > 270) && (e->Touch->x > 50) && (e->Touch->x < 190)) {
						moveTilesDown();
						CreateNewTile();
					}
					if ((e->Touch->y < 50) && (e->Touch->x > 50) && (e->Touch->x < 190)) {
						moveTilesUp();
						CreateNewTile();
					}
					if ((e->Touch->y > 50) && (e->Touch->y < 270) && (e->Touch->x < 40)) {
						moveTilesLeft();
						CreateNewTile();
					}
					if ((e->Touch->y > 50) && (e->Touch->y < 270) && (e->Touch->x > 200)) {
						moveTilesRight();
						CreateNewTile();
					}
				}
				draw_tiles();
				RedrawScore(score);
				if (e->Touch->y > 320) {
					return -1;		// Quit
				}
				
				
			case Event::TouchMove:
				break;
			default:
				;
		}
		return 0;
	}
};
INSTALL_APP(2048,_2Kstate);

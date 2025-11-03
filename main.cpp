// #include <iostream>
// #include <stdlib.h>
// #include <iomanip>
#include <SDL.h>
#include "SDL_opengl.h"

// using namespace std;

#define BLOCOS 19

//Funções

bool colisao(float Ax, float Ay, float Acomp, float Aalt, float Bx, float By, float Bcomp, float Balt) { //função boleana
	//lógica da colisão - Possibilidades
	if(Ay + Aalt < By) {
		return false;
	} else {
		if(Ay > By + Balt) {
			return false;
		} else {
			if(Ax + Acomp < Bx) {
				return false;
			} else {
				if(Ax > Bx + Bcomp) {
					return false;
				} else {
					return true;
				}
			}
		}
	}
}

struct Bloco {
	float x;
	float y;
	float comp;
	float alt;
	bool vivo;
};

int main(int argc, char* args[]) {

		SDL_Init(SDL_INIT_EVERYTHING);

		SDL_GL_SetAttribute(SDL_GL_RED_SIZE, 8);
		SDL_GL_SetAttribute(SDL_GL_GREEN_SIZE, 8);
		SDL_GL_SetAttribute(SDL_GL_BLUE_SIZE, 8);
		SDL_GL_SetAttribute(SDL_GL_ALPHA_SIZE, 8);
		SDL_GL_SetAttribute(SDL_GL_BUFFER_SIZE, 32);
		SDL_GL_SetAttribute(SDL_GL_DEPTH_SIZE, 16);
		SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1);

		SDL_WM_SetCaption("SK - Nosso primeiro jogo SDL", NULL);

		SDL_WM_SetIcon(SDL_LoadBMP("canada_sk.bmp"), NULL);
		// SDL_WM_SetIcon(SDL_LoadPNG("canada.png"), NULL);

		SDL_SetVideoMode(600, 400 , 32, SDL_OPENGL);

		glClearColor(1, 0, 0, 0);

		glViewport(0,0,600,400);

		glShadeModel(GL_SMOOTH);

		glMatrixMode(GL_PROJECTION);

		glLoadIdentity();

		glDisable(GL_DEPTH_TEST);

		bool executando = true;
		bool tema = true;
		bool telaCheia = true;

		SDL_Event eventos;

		float personX = 300;
		float personY = 350;
		float personComp = 50;
		float personAlt = 30;

		float inimigoX = 50;
		float inimigoY = 200;
		float inimigoCA = 30;

		//Velocidade do inimigo
		float velX = 0.5;
		float velY = 0.5;

		//Total de blocos
		float total = 19;

		Bloco blocos[BLOCOS];

		//Criação dos blocos
		for (int n = 0, x = 4, y = 10; n < BLOCOS; n++, x += 61) {
			if(x > 560) {
				x = 4;
				y += 23;
			}

			blocos[n].x = x;
			blocos[n].y = y;
			blocos[n].comp = 60;
			blocos[n].alt = 20;
			blocos[n].vivo = true;
		}

		bool esq = false, dir = false;

		while(executando) {
			while(SDL_PollEvent(&eventos)) {
				if(eventos.type == SDL_QUIT) {
					executando = false;
				}
				if(eventos.type == SDL_KEYUP && eventos.key.keysym.sym == SDLK_ESCAPE) {
					executando = false;
				}
				if(eventos.type == SDL_KEYUP && eventos.key.keysym.sym == SDLK_t) {
					if(tema == true) {
						glClearColor(1, 1, 1, 1);
						tema = false;
					} else {
						glClearColor(1, 0, 0, 0);
						tema = true;
					}
				}
				if(eventos.type == SDL_KEYUP && eventos.key.keysym.sym == SDLK_F11) {
					if(telaCheia == true) {
						SDL_SetVideoMode(1000, 600 , 32, SDL_OPENGL);
						glViewport(0, 0, 1000, 600);

						telaCheia = false;
					} else {
						SDL_SetVideoMode(600, 400 , 32, SDL_OPENGL);
						glViewport(0, 0, 600, 400);

						telaCheia = true;
					}
				}
				if(eventos.type == SDL_KEYDOWN) {
					if(eventos.key.keysym.sym == SDLK_LEFT) {
						esq = true;
					} else {
						if(eventos.key.keysym.sym == SDLK_RIGHT) {
							dir = true;
						}
					}
				} else {
					if(eventos.type == SDL_KEYUP) {
						if(eventos.key.keysym.sym == SDLK_LEFT) {
							esq = false;
						} else {
							if(eventos.key.keysym.sym == SDLK_RIGHT) {
								dir = false;
							}
						}
					}
				}
			}

			//LOGICA

			//Movimento personagem
			if(esq == true) {
				personX -= 4;
			} else {
				if(dir == true) {
					personX += 4;
				}
			}

			//Logica personagem bater na tela
			if(personX < 0) {
				personX = 0;
			} else {
				if(personX + personComp > 600) {
					personX = 600 - personComp;
				}
			}

			//Movimento Inimigo
			inimigoX += velX;

			for (int n = 0; n < BLOCOS; n++) {
				if(blocos[n].vivo == true) {
					if(colisao(inimigoX, inimigoY, inimigoCA, inimigoCA, blocos[n].x, blocos[n].y, blocos[n].comp, blocos[n].alt) == true) {
						velX = -velX;
						blocos[n].vivo = false;
						total -= 1; //decrescer menos um, vai diminuir um bloco na contagem
						break;
					}
				}
			}

			inimigoY += velY;

			for (int n = 0; n < BLOCOS; n++) {
				if(blocos[n].vivo == true) {
					if(colisao(inimigoX, inimigoY, inimigoCA, inimigoCA, blocos[n].x, blocos[n].y, blocos[n].comp, blocos[n].alt) == true) {
						velY = -velY;
						blocos[n].vivo = false;
						total -= 1; //decrescer menos um, vai diminuir um bloco na contagem
						break;
					}
				}
			}

			//Lógica ganhar o jogo
			if(total == 0) {
				// cout << "Você Ganhou o Jogo!" << endl;
				executando = false; //ganhou o jogo
			}

			//logica inimigo bater na tela
			if(inimigoX < 0) {
				velX = -velX;
			} else {
				if(inimigoX + inimigoCA > 600) {
					velX = -velX;
				} else {
					if(inimigoY < 0) {
						velY = -velY;
					} else {
						if(inimigoY + inimigoCA > 400) {
							// velY = -velY; //continuar invertendo
							executando = false; //game over - sai do jogo
						}
					}
				}
			}

			//Verificar se houve a colisão do personagem com inimigo
			if(colisao(inimigoX, inimigoY, inimigoCA, inimigoCA, personX, personY, personComp, personAlt) == true) {
				velY = -velY; //sem colisão com os lados
				// velX = -velX; // sem o bug de agarrar em cima
			}

			glClear(GL_COLOR_BUFFER_BIT);

			glPushMatrix();

			glOrtho(0, 600, 400, 0, -1, 1);

			glColor4ub(255, 255, 255, 255); //branco

			//Inicia desenho do personagem
			glBegin(GL_QUADS);

			glVertex2f(personX, personY);
			glVertex2f(personX+personComp, personY);
			glVertex2f(personX+personComp, personY+personAlt);
			glVertex2f(personX, personY+personAlt);

			glEnd();

			glColor4ub(130, 0, 0, 255); //vermelho escuro

			//Inicia desenho do inimigo
			glBegin(GL_QUADS);

			glVertex2f(inimigoX, inimigoY);
			glVertex2f(inimigoX+inimigoCA, inimigoY);
			glVertex2f(inimigoX+inimigoCA, inimigoY+inimigoCA);
			glVertex2f(inimigoX, inimigoY+inimigoCA);

			glEnd();

			//Inicia desenho dos blocos
			glBegin(GL_QUADS);

			glColor4ub(50, 0 , 0, 255);

			for (int n = 0; n < BLOCOS; n++) {
				if(blocos[n].vivo == true) {
					glVertex2f(blocos[n].x, blocos[n].y);
					glVertex2f(blocos[n].x + blocos[n].comp, blocos[n].y);
					glVertex2f(blocos[n].x + blocos[n].comp, blocos[n].y + blocos[n].alt);
					glVertex2f(blocos[n].x, blocos[n].y + blocos[n].alt);
				}
			}

			glEnd();

			glPopMatrix();

			SDL_GL_SwapBuffers();
		}

		printf("\n Executando \n");

		// SDL_Delay(5000);

		glDisable(GL_BLEND);

		SDL_Quit();

	return 0;
}

#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <math.h>
#include <locale.h>
#include "GL/glut.h"

#define MAXVERTEXS 30
#define NPOLYGON 6 
#define PHI 3.141572 

//  tipo de curvas ------
#define HERMITE 1
#define BEZIER 2
#define BSPLINE 3
#define CATMULLR 4

//  tipo de transformação ------
#define TRANSLACAO 1
#define ROTACAO 2
#define SCALA 3
#define CISALHA 4
#define ESPELHAR 5
#define MVPONTO 0

GLenum doubleBuffer;    

typedef struct spts 
{ 
    float v[3];
} tipoPto; 

tipoPto ptsCurva[MAXVERTEXS];
tipoPto ptsContrle[MAXVERTEXS];

int windW, windH;
int nPtsCtrole, nPtsCurva; // nppuntos;

int jaCurva = 0;
int ptoSelect = -1;
int tipoCurva = 0;
int tipoTransforma = 0;
float gAng =0.0f;
char ultimaAcao[128] = "Criar Pontos"; 

float gMatriz[3][3];

	// matriz de trabalho
float M[4][4] = 
	{{0.0, 0.0, 0.0, 0.0},
	 {0.0, 0.0, 0.0, 0.0},
	 {0.0, 0.0, 0.0, 0.0},
	 {0.0, 0.0, 0.0, 0.0}};

	// matriz de Hermite
float Mh[4][4] = 
	{{2.0, -2.0, 1.0, 1.0},
	 {-3.0, 3.0, -2.0, -1.0},
	 {0.0, 0.0, 1.0, 0.0},
	 {1.0, 0.0, 0.0, 1.0}};

	// matriz de Bezier
float Mb[4][4] = 
	{{-1.0, 3.0, -3.0, 1.0},
	 {3.0, -6.0, 3.0, 0.0},
	 {-3.0, 3.0, 0.0, 0.0},
	 {1.0, 0.0, 0.0, 0.0}};

	// matriz de B-spline  * 6
float Ms[4][4] = 
	{{-1.0, 3.0, -3.0, 1.0},
	 {3.0, -6.0, 3.0, 0.0},
	 {-3.0, 0.0, 3.0, 0.0},
	 {1.0, 4.0, 1.0, 0.0}};

	// matriz de Catmull Rom  * 2
float Mc[4][4] = 
	{{-1.0, 3.0, -3.0, 1.0},
	 {2.0, -5.0, 4.0, -1.0},
	 {-1.0, 0.0, 1.0, 0.0},
	 {0.0, 2.0, 0.0, 0.0}};

float MCor[9][3] =
	{
	 {1.0, 0.5, 0.0},
	 {0.8, 0.7, 0.5},
	 {0.5, 0.5, 0.5},
	 {0.5, 1.0, 0.5},
	 {0.5, 0.5, 1.0},
	 {1.0, 0.5, 1.0},
	 {0.0, 0.0, 1.0},
	 {0.0, 1.0, 0.0},
	 {1.0, 0.0, 0.0}
	};
int nCors = 9;

void matrizIdentidade(void) {
	gMatriz[0][0] = 1.0f;   gMatriz[0][1] = 0.0f;    gMatriz[0][2] = 0.0f;
	gMatriz[1][0] = 0.0f;   gMatriz[1][1] = 1.0f;    gMatriz[1][2] = 0.0f;
	gMatriz[2][0] = 0.0f;   gMatriz[2][1] = 0.0f;    gMatriz[2][2] = 1.0f;
}

void drawTextScreen(int x, int y, const char *txt) {
    glPushAttrib(GL_ENABLE_BIT | GL_COLOR_BUFFER_BIT | GL_TRANSFORM_BIT);
    glDisable(GL_LIGHTING);
    glDisable(GL_DEPTH_TEST);

    glColor3f(1.0f, 0.0f, 0.0f);        // cor do texto
    glWindowPos2i(x, y);                // (0,0) é canto inferior esquerdo da janela

    for (const char *p = txt; *p; ++p) {
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, *p);
    }

    glPopAttrib();
}
void calCentro(float cc[])
{
     int i;
    // computando o centroide
     cc[0] = cc[1] = cc[2] = 0.0f;    
     for (i=0; i<nPtsCtrole; i++) {
		cc[0] += ptsContrle[i].v[0];
		cc[1] += ptsContrle[i].v[1];
		cc[2] += ptsContrle[i].v[2];
	 }
     cc[0] /= nPtsCtrole;     
     cc[1] /= nPtsCtrole;     
     cc[2] /= nPtsCtrole;   
}


void ptoCurva(float t, int j, float pp[3])
{
    int i, ji;
	float cc;
    tipoPto ptsCont[MAXVERTEXS];

	pp[0]=pp[1]=pp[2]=0.0;

		// preparando os pontos de controle por causa de hermite
	for(i=0; i<4; i++)
	{
		ji = (j+i)%nPtsCtrole;
		ptsCont[i].v[0] = ptsContrle[ji].v[0];
		ptsCont[i].v[1] = ptsContrle[ji].v[1];
		ptsCont[i].v[2] = ptsContrle[ji].v[2];
	}
	
	if(tipoCurva == HERMITE) {
		ptsCont[j].v[0] = ptsContrle[j+1].v[0];
		ptsCont[j].v[1] = ptsContrle[j+1].v[1];
		ptsCont[j].v[2] = ptsContrle[j+1].v[2];

		ptsCont[j+1].v[0] = ptsContrle[j+2].v[0];
		ptsCont[j+1].v[1] = ptsContrle[j+2].v[1];
		ptsCont[j+1].v[2] = ptsContrle[j+2].v[2];
		
		ptsCont[j+2].v[0] = ptsContrle[j].v[0] - ptsContrle[j+1].v[0];
		ptsCont[j+2].v[1] = ptsContrle[j].v[1] - ptsContrle[j+1].v[1];
		ptsCont[j+2].v[2] = ptsContrle[j].v[2] - ptsContrle[j+1].v[2];

		ptsCont[j+3].v[0] = ptsContrle[j+3].v[0] - ptsContrle[j+2].v[0];
		ptsCont[j+3].v[1] = ptsContrle[j+3].v[1] - ptsContrle[j+2].v[1];
		ptsCont[j+3].v[2] = ptsContrle[j+3].v[2] - ptsContrle[j+2].v[2];
	}

	for(i=0; i<4; i++)
	{
		cc = t*t*t*M[0][i] + t*t*M[1][i] + t*M[2][i] + M[3][i];
		pp[0] += cc * ptsCont[i].v[0];
		pp[1] += cc * ptsCont[i].v[1];
		pp[2] += cc * ptsCont[i].v[2];
	}
}

void operaTransforma(float v[]) {
	float temp[3];
	int i, j;
	  // temp = Matriz x vetor
	for(i=0; i<3; i++) {
		temp[i] = 0.0f;
		for(j=0; j<3; j++)
			temp[i] = temp[i] + gMatriz[i][j] * v[j];
	}
	  // copia vetor resultando no vetor original
	for(i=0; i<3; i++)
		v[i] = temp[i];
}

void translate(float dx, float dy){

	int i;
  matrizIdentidade();    // gera a matriz de identidade gMatriz
     
  // preenche matriz translacao:  [ 1  0  dx |  0  1  dy |  0  0  1 ] 
  gMatriz[0][2] = dx;
  gMatriz[1][2] = dy;
    
  // opera transforma??o de cada vetor v?rtice
	for (i=0; i<nPtsCtrole; i++) 
		operaTransforma (ptsContrle[i].v);
}

void rotate(float dx, float dy)
{
     int i; 
     float oo, teta, vc[3]; 
     
     // calculo do angulo 
     // ----------------------------------------------
     // seja vetor do centro para o vertice: vv 
     // dd = (dx, dy) ? o vetor deslocalmento do mouse
     // oo = vv x dd  (produto vetorial)
     // se oo positivo ==> rota antihorario;  
     // se oo negativo ==> rota horario
     // ----------------------------------------------
 
     calCentro(vc);                    // calculo vetor vc ao centro geom?tric do pol?gono
     translate(-1*vc[0], -1*vc[1]);    // translada o pol?go ao origem em -vc
     
     // determinando o angulo: 
     
	    // produto vetorial --> (v[0], v[1]) x (dx, dy)  
     oo = ptsContrle[ptoSelect].v[1] * dx - ptsContrle[ptoSelect].v[0] * dy;
     
     	// oo ? esacalar positivo (horaria) ou negativo (anti-horaria)

     teta = gAng;                // angulo constante definido no init
     if(oo>0.0f)
        teta = -1.0f * gAng; 		 

		// Define a matriz de Rotacao	 
 	 matrizIdentidade();  
 	 gMatriz[0][0] = cos(teta);    gMatriz[0][1] = -sin(teta);
 	 gMatriz[1][0] = sin(teta);    gMatriz[1][1] = cos(teta);
 	 
    	// opera transforma??o Rotacao de cada vetor v?rtice
	 for (i=0; i<nPtsCtrole; i++) 
		operaTransforma (ptsContrle[i].v);
 	 
     translate(vc[0], vc[1]);     // o poligo ? tranladado para sua posicao original
}

void scale(float dx, float dy)
{
     int i; 
     float sx, sy, vc[3]; 
     
     // calculo do angulo 
     // ----------------------------------------------
     // seja vetor do centro para o vertice: vv 
     // dd = (dx, dy) ? o vetor deslocalmento do mouse
     // oo = vv x dd  (produto vetorial)
     // se oo positivo ==> rota antihorario;  
     // se oo negativo ==> rota horario
     // ----------------------------------------------
 
     calCentro(vc);                    // calculo vetor vc ao centro geom?tric do pol?gono
     translate(-1*vc[0], -1*vc[1]);    // translada o pol?go ao origem em -vc
     
     // determinando coeficiente de escala sx  e  sy: 
     	
	 sx = 1+dx/ptsContrle[ptoSelect].v[0];
	 sy = 1+dy/ptsContrle[ptoSelect].v[1];	 

		// Define a matriz de Rotacao	 
 	 matrizIdentidade();  
 	 gMatriz[0][0] = sx; gMatriz[1][1] = sy;
 	 
    	// opera transforma??o Rotacao de cada vetor v?rtice
	 for (i=0; i<nPtsCtrole; i++) 
		operaTransforma (ptsContrle[i].v);
 	 
     translate(vc[0], vc[1]);     // o poligo ? tranladado para sua posicao original
}

void shear(float dx, float dy)
{
     int i; 
     float kx, ky, vc[3]; 
     
     // calculo do angulo 
     // ----------------------------------------------
     // seja vetor do centro para o vertice: vv 
     // dd = (dx, dy) ? o vetor deslocalmento do mouse
     // oo = vv x dd  (produto vetorial)
     // se oo positivo ==> rota antihorario;  
     // se oo negativo ==> rota horario
     // ----------------------------------------------
 
     calCentro(vc);                    // calculo vetor vc ao centro geom?tric do pol?gono
     translate(-1*vc[0], -1*vc[1]);    // translada o pol?go ao origem em -vc
     
     // determinando coeficiente de escala sx  e  sy: 
     	
	 kx = dx/ptsContrle[ptoSelect].v[1];
	 ky = dy/ptsContrle[ptoSelect].v[0];	 

		// Define a matriz de Rotacao	 
 	 matrizIdentidade();  
 	 gMatriz[0][1] = kx; gMatriz[1][0] = ky;
 	 
    	// opera transforma??o Rotacao de cada vetor v?rtice
	 for (i=0; i<nPtsCtrole; i++) 
		operaTransforma(ptsContrle[i].v);
 	 
     translate(vc[0], vc[1]);     // o poligo ? tranladado para sua posicao original
}

void mirror(float dx, float dy)
{
     int i; 
     float mx, my, vc[3]; 
     
     // calculo do angulo 
     // ----------------------------------------------
     // seja vetor do centro para o vertice: vv 
     // dd = (dx, dy) ? o vetor deslocalmento do mouse
     // oo = vv x dd  (produto vetorial)
     // se oo positivo ==> rota antihorario;  
     // se oo negativo ==> rota horario
     // ----------------------------------------------
 
     calCentro(vc);                    // calculo vetor vc ao centro geom?tric do pol?gono
     translate(-1*vc[0], -1*vc[1]);    // translada o pol?go ao origem em -vc
     
     // determinando coeficiente de escala sx  e  sy: 
     	
     mx = abs(dx);
     if(mx>0.1f)
     	mx = -1.0f;
     else
     	mx = 1.0f;
     	
	 my = abs(dy);
     if(my>0.1f)
     	my = -1.0f;
     else
     	my = 1.0f;
		     	 
		// Define a matriz de Rotacao	 
 	 matrizIdentidade();  
 	 gMatriz[0][0] = mx; gMatriz[1][1] = my;
 	 
    	// opera transforma??o Rotacao de cada vetor v?rtice
	 for (i=0; i<nPtsCtrole; i++) 
		operaTransforma (ptsContrle[i].v);
 	 
     translate(vc[0], vc[1]);     // o poligo ? tranladado para sua posicao original
}



void init(void)
{
	int i;

	jaCurva = 0;

	nPtsCtrole = 0;
	nPtsCurva = 0;
	strcpy(ultimaAcao, "Criar Pontos");

	for(i=0; i<MAXVERTEXS; i++)
	{
		ptsContrle[i].v[0] = 0.0;
		ptsContrle[i].v[1] = 0.0;
		ptsContrle[i].v[2] = 1.0;

		ptsCurva[i].v[0] = 0.0;
		ptsCurva[i].v[1] = 0.0;
		ptsCurva[i].v[2] = 1.0;
	}
	gAng = (2.0f * PHI)/360.0f;
}


static void Key(unsigned char key, int x, int y)
{
    switch (key) 
	{
      case 27:
			exit(0);
			break;
      case 8:
			init();
			break;
      case 49:
			seletorCurva(HERMITE);
			break;
      case 50:
			seletorCurva(BEZIER);
			break;
      case 51:
			seletorCurva(BSPLINE);
			break;
      case 52:
			seletorCurva(CATMULLR);
			break;
      case 109:
			seletorTransforma(TRANSLACAO);
			break;
      case 114:
			seletorTransforma(ROTACAO);
			break;
      case 115:
			seletorTransforma(SCALA);
			break;
      case 101:
			seletorTransforma(ESPELHAR);
			break;
      case 99:
			seletorTransforma(CISALHA);
			break;
      case 112:
			seletorTransforma(MVPONTO);
			break;
			default:
			 	printf("tecla: %d",key);
			break;
    }
		glutPostRedisplay();
}

void coord_line(void)
{
    glLineWidth(2);

	glColor3f(1.0, 0.0, 0.0);

	// vertical line

	glBegin(GL_LINE_STRIP);
		glVertex2f(-windW, 0);
		glVertex2f(windW, 0);
    glEnd();

	// horizontal line 

    glBegin(GL_LINE_STRIP);
		glVertex2f(0, -windH);
		glVertex2f(0, windH);
    glEnd();
}

void verticesDraw(int n, tipoPto vertices[MAXVERTEXS], float cr, float cg, float cb)
{
	int i;
	glColor3f(cb, cg, cr);
	glPointSize(5);
	glBegin(GL_POINTS); 
	for(i=0; i<n; i++)
		glVertex2f(vertices[i].v[0], vertices[i].v[1]);
	glEnd();
}

void Poligono(int n, tipoPto vertices[MAXVERTEXS], float cb, float cg, float cr )
{
	int i;

	glColor3f(cb, cg, cr); 

	glBegin(GL_LINE_STRIP);
	for(i=0; i<n; i++) {
		glVertex2fv(vertices[i].v);
	}
	glEnd();
}

void geraCurva(int j)
{
	float t=0.0;
	float dt;

	if (nPtsCtrole>3)
	{
		dt = 1.0f / ((float)(MAXVERTEXS - 1));
		for(nPtsCurva = 0; nPtsCurva<MAXVERTEXS; nPtsCurva++)
		{
			t = (float)(nPtsCurva)*dt;
			ptoCurva(t, j, ptsCurva[nPtsCurva].v);
		}
		jaCurva = 1;
	}
}

static void Draw(void)
{
	int c, j=0;
    glClearColor(1.0, 1.0, 1.0, 0.0);
    glClear(GL_COLOR_BUFFER_BIT);

	coord_line();	                                       // define eixos do sistema cartesiano
	
	verticesDraw(nPtsCtrole, ptsContrle, 0.0, 1.0, 0.0);   // Mostra os pontos de controle
	Poligono(nPtsCtrole, ptsContrle, 0.0, 0.0, 0.0);	   // mostra o polígono de controle

	if(jaCurva)		                                       // opcao ativa para as curvas
		while(j<nPtsCtrole){
			geraCurva(j);                                  // gera o pedaço da curva
			c = j%(nCors-3);		                       // define indico da cor do pedaço
				// mostra o pedaço da curva
			Poligono(nPtsCurva, ptsCurva, MCor[c][0], MCor[c][1], MCor[c][2]);	 
			j++;
		}

		drawTextScreen(10, 20, ultimaAcao);

    if (doubleBuffer) 
	{
	   glutSwapBuffers(); 
    } else {
	   glFlush();     
    }
}

static void Args(int argc, char **argv)
{
    GLint i;

    doubleBuffer = GL_FALSE;

    for (i = 1; i < argc; i++) 
	{
	   if (strcmp(argv[i], "-sb") == 0)   
	   {
	      doubleBuffer = GL_FALSE;
	   } else if (strcmp(argv[i], "-db") == 0) 
	   {
	      doubleBuffer = GL_TRUE;
	   }
    }
}

void seletorCurva(int option){
	int i, j;

	tipoCurva = option;
	if (nPtsCtrole>3) {
		switch (option) 
		{
			case HERMITE: 
				jaCurva = 1;
				for(i=0; i<4; i++)           // M := Mh  <--  como matiz de HERMITE
					for(j=0; j<4; j++)
						M[i][j] = Mh[i][j];
				break;

			case BEZIER:
				jaCurva=1;
				for(i=0; i<4; i++)           // M := Mb  <-- copia matriz de BEZIER
					for(j=0; j<4; j++)
						M[i][j] = Mb[i][j];
				break;

			case BSPLINE:
				jaCurva=1;
				for(i=0; i<4; i++)           // M := Ms  <-- copia matriz de BSPLINE
					for(j=0; j<4; j++)
						M[i][j] = Ms[i][j] / 6;
				break;

			case CATMULLR: 
				jaCurva = 1;
				for(i=0; i<4; i++)            // M := Mc  <-- copia matriz de CatMULLR
					for(j=0; j<4; j++)
						M[i][j] = Mc[i][j] / 2;
				break;
		break;
		}	
	}

}

void processMenuCurvas(int option) 
{
	seletorCurva(option);
	glutPostRedisplay(); 
}

void seletorTransforma(int option){
	if(!jaCurva) return;
	printf("Transforma opcao %d \n", option);
	switch (option){
		case TRANSLACAO:
			strcpy(ultimaAcao, "Translacao");
			break;
		case ROTACAO:
			strcpy(ultimaAcao, "Rotacao");
			break;
		case SCALA:
			strcpy(ultimaAcao, "Escala");
			break;
		case CISALHA:
			strcpy(ultimaAcao, "Cisalha");
			break;
		case ESPELHAR:
			strcpy(ultimaAcao, "Espelhar");
			break;
		case MVPONTO:
			strcpy(ultimaAcao, "Mover ponto");
			break;
	}
	tipoTransforma = option;
}

void processMenuTransforma(int option) 
{
	seletorTransforma(option);
	glutPostRedisplay();
}

void processMenuEvents(int option) 
{
	printf("Menu opcao %d \n", option); 

	switch (option) 
	{
		case 1: Poligono(nPtsCtrole, ptsContrle, 0.0, 1.0, 0.0); break;
		case 2: init();
		break;
	}
	glutPostRedisplay();
}


void createGLUTMenus() 
{
	int menu, submenu1, submenu2;

	submenu1 = glutCreateMenu(processMenuCurvas);
	glutAddMenuEntry("Hermite", HERMITE);
	glutAddMenuEntry("Bezier", BEZIER);
	glutAddMenuEntry("B-Spline", BSPLINE);
	glutAddMenuEntry("CatmullR", CATMULLR);

    submenu2 = glutCreateMenu(processMenuTransforma);
	glutAddMenuEntry("Translacao", TRANSLACAO);
	glutAddMenuEntry("Rotacao", ROTACAO);
	glutAddMenuEntry("Scala", SCALA);
	glutAddMenuEntry("Cisalha", CISALHA);
	glutAddMenuEntry("Espelhar", ESPELHAR);
	glutAddMenuEntry("Manipular Pto", MVPONTO);

	menu = glutCreateMenu(processMenuEvents);
	glutAddMenuEntry("Poligono de Control",1);
	glutAddSubMenu("Tipo de Curva",submenu1);
	glutAddSubMenu("Transformacao",submenu2);
	glutAddMenuEntry("Limpar Todo...",2);
	glutAttachMenu(GLUT_RIGHT_BUTTON);
} 

void motion(int x, int y)
{
	float dx, dy;
	if(ptoSelect==-1) return;
	x = x - windW; y = windH - y;
	if(jaCurva)
		if(!tipoTransforma)
		{
			ptsContrle[ptoSelect].v[0] = (float)x;
			ptsContrle[ptoSelect].v[1] = (float)y;
		}
		else
		{
			dx = x - ptsContrle[ptoSelect].v[0];
			dy = y - ptsContrle[ptoSelect].v[1];

			switch (tipoTransforma) 
			{
				case TRANSLACAO:
					translate( dx, dy);
					//rocTranslacao();
					break;

				case ROTACAO:
					rotate( dx, dy);
					//procRotacao();
					break;

				case SCALA:
					scale(dx, dy);
				//	procScala();
					break;

				case CISALHA:
					shear(dx, dy);
				//	procCisalha();
					break;

				case ESPELHAR:
					mirror(dx, dy);
				//	procCisalha();
					break;

				break;
			}
		}

	Draw();

	glutPostRedisplay();
}

int buscaPuntoClick(int x, int y)
{
	int i;
	float dx, dy, dd;

	ptoSelect = -1;
	for(i=0; i<nPtsCtrole; i++)
	{
		dx = ptsContrle[i].v[0] - (float)x;
		dy = ptsContrle[i].v[1] - (float)y;
		dd = sqrt(dx*dx + dy*dy);
		if(dd < 3.00)
		{
			ptoSelect = i;
			break;
		}
	}
	return ptoSelect;
}

void mouse(int button, int state, int x, int y)
{ 
	   // esta aqui porque ocorreu um evento: Buttom de mause foi presionado ou solto 
	   // estando o cursor na posição (x, y) de canvas
	if(button == GLUT_LEFT){
		if(state == GLUT_UP)
		{
			x = x - windW; 
			y = windH - y;
			if(!jaCurva)        // ainda esta na geracao dos pontos de controle
			{
				// gera UM ponto de controle por cada CLICK
				glColor3f(0.0, 1.0, 0.0);
				glPointSize(3);
				glBegin(GL_POINTS); 
				glVertex2i(x, y);
				glEnd();

				ptsContrle[nPtsCtrole].v[0] = (float)x;
				ptsContrle[nPtsCtrole].v[1] = (float)y;
				nPtsCtrole++;
			}
		}else {
			if(jaCurva){
				x = x - windW; 
				y = windH - y;
				ptoSelect = buscaPuntoClick(x, y);
				printf("\n clipVetex: %d ", ptoSelect);
			}
		}
	}
		glutPostRedisplay();
}

static void Reshape(int width, int height)
{
    windW = width/2;
    windH = height/2;

    glViewport(0, 0, width, height);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    
    gluOrtho2D(-windW, windW, -windH, windH);

    glMatrixMode(GL_MODELVIEW);

	Draw();
}

int main(int argc, char **argv)
{
		setlocale(LC_CTYPE, "pt_BR.ISO-8859-1"); // ajuda no X11
    GLenum type;

    glutInit(&argc, argv);
    Args(argc, argv);

    type = GLUT_RGB;
    type |= (doubleBuffer) ? GLUT_DOUBLE : GLUT_SINGLE;

    glutInitDisplayMode(type);
    glutInitWindowSize(600, 500);
    glutCreateWindow("Basic Program Using Glut and Gl");

	init();

    glutReshapeFunc(Reshape);
    glutKeyboardFunc(Key);
    glutDisplayFunc(Draw);

	glutMotionFunc(motion);
	glutMouseFunc(mouse);

	createGLUTMenus();  

    glutMainLoop();

	return (0);
}

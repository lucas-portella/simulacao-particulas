#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "include/raylib.h"


/* Definicoes para visualizacao grafica */
#define SCREEN_HEIGTH	600
#define SCREEN_WIDTH	1200

typedef struct {
	double x;
	double y;
} vetor;

typedef struct {
	vetor posicao;
	vetor velocidade;
	double raio;
	double massa;
} particula;


particula DefineParticula (double px, double py, double vx, double vy, double raio, double massa) {
	particula p;

	p.posicao.x = px;
	p.posicao.y = py;
	p.velocidade.x = vx;
	p.velocidade.y = vy;
	p.raio = raio;
	p.massa = massa;

	return p;
}

double ModuloVetor (vetor v) {
	return sqrt((v.x*v.x + v.y*v.y));
}

int ModuloVelocidadeParticula (particula p) {
	return ModuloVetor(p.velocidade);
}

int HouveColisao (particula p1, particula p2) {
	vetor distancia;
	distancia.x = p1.posicao.x - p2.posicao.x;
	distancia.y = p1.posicao.y - p2.posicao.y;

	return (ModuloVetor(distancia) <= (p1.raio + p2.raio)) ? 1 : 0;
}

vetor VersorNormal (vetor v1, vetor v2) {
	vetor n;

	n.x = v1.x - v2.x;
	n.y = v1.y - v2.y;

	double modulo = ModuloVetor (n);

	n.x = n.x / modulo;
	n.y = n.y / modulo;

	return n;
}

vetor VersorTangente (vetor versorNormal) {
	vetor t;

	t.x = - versorNormal.y;
	t.y = versorNormal.x;

	return t;
}

/* pressupoe que exista colisao */
void TrataColisao (particula *p1, particula *p2) {
	vetor n = VersorNormal (p1->posicao, p2->posicao);
	vetor t = VersorTangente (n);

	double v1n = p1->velocidade.x * n.x + p1->velocidade.y * n.y;
	double v1t = p1->velocidade.x * t.x + p1->velocidade.y * t.y;

	double v2n = p2->velocidade.x * n.x + p2->velocidade.y * n.y;
	double v2t = p2->velocidade.x * t.x + p2->velocidade.y * t.y;
	
	double v1n_f = (v1n * (p1->massa - p2->massa) + 2 * p2->massa * v2n)
					/ (p1->massa + p2->massa);

	double v2n_f = (v2n * (p2->massa - p1->massa) + 2 * p1->massa * v1n)
					/ (p1->massa + p2->massa);

	vetor velNormalP1 = { v1n_f * n.x, v1n_f * n.y};
	vetor velTangP1 = { v1t * t.x, v1t * t.y };

	vetor velNormalP2 = { v2n_f * n.x, v2n_f * n.y};
	vetor velTangP2 = { v2t * t.x, v2t * t.y };

	p1->velocidade.x = velNormalP1.x + velTangP1.x;
	p1->velocidade.y = velNormalP1.y + velTangP1.y;

	p2->velocidade.x = velNormalP2.x + velTangP2.x;
	p2->velocidade.y = velNormalP2.y + velTangP2.y;
}

void AtualizaPosicao (particula *p) {
	p->posicao.x = p->posicao.x + p->velocidade.x;
	p->posicao.y = p->posicao.y + p->velocidade.y;
}

double CalculaEnergiaCineticaSistema (particula p1, particula p2) {
	double v1, v2;

	v1 = ModuloVetor (p1.velocidade);
	v2 = ModuloVetor (p2.velocidade);

	return p1.massa * v1 * v1 / 2 + p2.massa * v2 * v2 / 2;
}

vetor CalculaMomentoLinearSistema (particula p1, particula p2) {
	vetor momento;

	momento.x = p1.massa * p1.velocidade.x + p2.massa * p2.velocidade.x;

	momento.y = p1.massa * p1.velocidade.y + p2.massa * p2.velocidade.y;
		
	return momento;
}

int main (void) {
	int colisoes = 0;
	particula p1 = DefineParticula (55, 90, 5, 3, 25, 10);
	particula p2 = DefineParticula (SCREEN_WIDTH - 55, 90, -2, 7, 25, 10);

	InitWindow (SCREEN_WIDTH, SCREEN_HEIGTH, "Colisoes");

	while (!WindowShouldClose()) {
		
		AtualizaPosicao (&p1);
		AtualizaPosicao (&p2);

		if ((p1.posicao.x - p1.raio) <= 0 || (p1.posicao.x + p1.raio) >= SCREEN_WIDTH)
			p1.velocidade.x = - p1.velocidade.x;

		if ((p1.posicao.y - p1.raio) <= 0 || (p1.posicao.y + p1.raio) >= SCREEN_HEIGTH)
			p1.velocidade.y = - p1.velocidade.y;

		if ((p2.posicao.x - p2.raio) <= 0 || (p2.posicao.x + p2.raio) >= SCREEN_WIDTH)
			p2.velocidade.x = - p2.velocidade.x;

		if ((p2.posicao.y - p2.raio) <= 0 || (p2.posicao.y + p2.raio) >= SCREEN_HEIGTH)
			p2.velocidade.y = - p2.velocidade.y;

		if (HouveColisao(p1, p2)) {
			printf("Colisao %d:\n", ++colisoes);
			printf("\tVelocidade P1 Inicial: (%d,%d)\n", (int)p1.velocidade.x, (int)p1.velocidade.y);
			printf("\tVelocidade P2 Inicial: (%d,%d)\n", (int)p2.velocidade.x, (int)p2.velocidade.y);
			/*
			if (p1.posicao.x == p2.posicao.x && p1.posicao.y == p2.posicao.y)
				continue;
			vetor normal = VersorNormal(p1.posicao, p2.posicao);
			vetor tangente = VersorTangente (normal);
			printf ("Colisao %d:\n\tVersor Normal: (%d,%d)\n\tVersor Tangente:(%d,%d)\n",
			++colisoes, normal.x, normal.y, tangente.x, tangente.y);
			*/
			TrataColisao (&p1, &p2);
			printf("\tVelocidade P1 Final: (%d,%d)\n", (int)p1.velocidade.x, (int)p1.velocidade.y);
			printf("\tVelocidade P2 Final: (%d,%d)\n", (int)p2.velocidade.x, (int)p2.velocidade.y);
			double ek = CalculaEnergiaCineticaSistema (p1, p2);
			vetor momento = CalculaMomentoLinearSistema (p1, p2);

			printf("\tEnergia Cinetica Sistema: %.3f J\n", ek);
			printf("\tMomento Linear Sistema: (%.3f, %.3f) kg.m/s\n", momento.x, momento.y);
		}

		BeginDrawing();
		ClearBackground (BLACK);
		DrawCircle((int)p1.posicao.x, (int)p1.posicao.y, (int)p1.raio, YELLOW);
		DrawCircle((int)p2.posicao.x, (int)p2.posicao.y, (int)p2.raio, BLUE);
		EndDrawing();
	}
	
	CloseWindow();
	
	return 0;
}

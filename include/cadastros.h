#ifndef CADASTROS_H
#define CADASTROS_H

#include "modelos.h"

void limparBufferEntrada();
int lerInteiroSeguro(const char* mensagem);
int lerInteiroNoIntervalo(const char* mensagem, int minimo, int maximo);
void lerTextoObrigatorio(const char* mensagem, char destino[]);
bool textoEstaVazio(const char* texto);

bool inserirPessoa(BaseDados& base, const Pessoa& novaPessoa, char erro[]);
bool inserirOcorrencia(BaseDados& base, const Ocorrencia& novaOcorrencia, char erro[]);
bool inserirEvidencia(BaseDados& base, const Evidencia& novaEvidencia, char erro[]);
bool vincularEvidencias(BaseDados& base, int idOrigem, int idDestino, char erro[]);

void cadastrarPessoa(BaseDados& base);
void cadastrarOcorrencia(BaseDados& base);
void cadastrarEvidencia(BaseDados& base);

#endif

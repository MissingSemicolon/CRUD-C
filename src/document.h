#ifndef DOCUMENT_H
#define DOCUMENT_H

#include <libpq-fe.h>
#include <stdbool.h>

typedef struct {
    int id;
    char nome[256];
    char tipo[51];
    char responsavel[256];
    char data_insercao[50];
    char data_atualizacao[50];
    char data_remocao[50];
    char data_vencimento[50];
    char descricao[1024];
    bool ativo;
} Documento;

bool create_document(PGconn* conn, const Documento* doc);

bool get_document(PGconn* conn, int id, Documento* doc);

void list_active_documents(PGconn* conn);

bool update_document(PGconn* conn, int id, const Documento* doc);

bool soft_delete_document(PGconn* conn, int id);

bool hard_delete_document(PGconn* conn, int id);

#endif

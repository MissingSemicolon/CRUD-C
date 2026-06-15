#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "document.h"

bool create_document(PGconn* conn, const Documento* doc) {
    const char* paramValues[5];
    paramValues[0] = doc->nome;
    paramValues[1] = doc->tipo;
    paramValues[2] = doc->responsavel;
    if (strlen(doc->data_vencimento) > 0) paramValues[3] = doc->data_vencimento; else paramValues[3] = NULL;
    if (strlen(doc->descricao) > 0) paramValues[4] = doc->descricao; else paramValues[4] = NULL;

    const char* query = "INSERT INTO documento (nome, tipo, responsavel, data_vencimento, descricao, data_atualizacao) VALUES ($1, $2, $3, $4::timestamp, $5, now()) RETURNING id";
    
    PGresult* res = PQexecParams(conn, query, 5, NULL, paramValues, NULL, NULL, 0);

    if (PQresultStatus(res) != PGRES_TUPLES_OK) {
        fprintf(stderr, "Failed to create document: %s", PQerrorMessage(conn));
        PQclear(res);
        return false;
    }

    printf("Document created successfully with ID: %s\n", PQgetvalue(res, 0, 0));
    PQclear(res);
    return true;
}

bool get_document(PGconn* conn, int id, Documento* doc) {
    char idStr[12];
    snprintf(idStr, sizeof(idStr), "%d", id);
    const char* paramValues[1] = { idStr };

    const char* query = "SELECT id, nome, tipo, responsavel, descricao, ativo FROM documento WHERE id = $1 AND ativo = true AND data_remocao IS NULL";
    
    PGresult* res = PQexecParams(conn, query, 1, NULL, paramValues, NULL, NULL, 0);

    if (PQresultStatus(res) != PGRES_TUPLES_OK || PQntuples(res) == 0) {
        fprintf(stderr, "Document not found or removed.\n");
        PQclear(res);
        return false;
    }

    doc->id = atoi(PQgetvalue(res, 0, 0));
    strncpy(doc->nome, PQgetvalue(res, 0, 1), sizeof(doc->nome));
    strncpy(doc->tipo, PQgetvalue(res, 0, 2), sizeof(doc->tipo));
    strncpy(doc->responsavel, PQgetvalue(res, 0, 3), sizeof(doc->responsavel));
    
    if (!PQgetisnull(res, 0, 4)) {
        strncpy(doc->descricao, PQgetvalue(res, 0, 4), sizeof(doc->descricao));
    } else {
        doc->descricao[0] = '\0';
    }
    
    doc->ativo = strcmp(PQgetvalue(res, 0, 5), "t") == 0;

    PQclear(res);
    return true;
}

void list_active_documents(PGconn* conn) {
    const char* query = "SELECT id, nome, tipo, responsavel FROM documento WHERE ativo = true AND data_remocao IS NULL ORDER BY id ASC";
    PGresult* res = PQexec(conn, query);

    if (PQresultStatus(res) != PGRES_TUPLES_OK) {
        fprintf(stderr, "Failed to retrieve documents: %s", PQerrorMessage(conn));
        PQclear(res);
        return;
    }

    int rows = PQntuples(res);
    printf("\n--- Active Documents (%d found) ---\n", rows);
    for (int i = 0; i < rows; i++) {
        printf("ID: %s | Nome: %s | Tipo: %s | Responsavel: %s\n",
               PQgetvalue(res, i, 0),
               PQgetvalue(res, i, 1),
               PQgetvalue(res, i, 2),
               PQgetvalue(res, i, 3));
    }
    printf("-----------------------------------\n\n");
    PQclear(res);
}

bool update_document(PGconn* conn, int id, const Documento* doc) {
    char idStr[12];
    snprintf(idStr, sizeof(idStr), "%d", id);
    
    const char* paramValues[3];
    paramValues[0] = doc->nome;
    paramValues[1] = doc->responsavel;
    paramValues[2] = idStr;

    // Use Postgres now() for data_atualizacao
    const char* query = "UPDATE documento SET nome = $1, responsavel = $2, data_atualizacao = now() WHERE id = $3 AND ativo = true RETURNING id";
    
    PGresult* res = PQexecParams(conn, query, 3, NULL, paramValues, NULL, NULL, 0);

    if (PQresultStatus(res) != PGRES_TUPLES_OK || PQntuples(res) == 0) {
        fprintf(stderr, "Failed to update document or document not found: %s", PQerrorMessage(conn));
        PQclear(res);
        return false;
    }

    printf("Document updated successfully.\n");
    PQclear(res);
    return true;
}

bool soft_delete_document(PGconn* conn, int id) {
    char idStr[12];
    snprintf(idStr, sizeof(idStr), "%d", id);
    const char* paramValues[1] = { idStr };

    const char* query = "UPDATE documento SET ativo = false, data_remocao = now() WHERE id = $1 RETURNING id";
    
    PGresult* res = PQexecParams(conn, query, 1, NULL, paramValues, NULL, NULL, 0);

    if (PQresultStatus(res) != PGRES_TUPLES_OK || PQntuples(res) == 0) {
        fprintf(stderr, "Failed to remove document or document not found: %s", PQerrorMessage(conn));
        PQclear(res);
        return false;
    }

    printf("Document removed successfully (soft delete).\n");
    PQclear(res);
    return true;
}

bool hard_delete_document(PGconn* conn, int id) {
    char idStr[12];
    snprintf(idStr, sizeof(idStr), "%d", id);
    const char* paramValues[1] = { idStr };

    const char* query = "DELETE FROM documento WHERE id = $1 RETURNING id";
    
    PGresult* res = PQexecParams(conn, query, 1, NULL, paramValues, NULL, NULL, 0);

    if (PQresultStatus(res) != PGRES_TUPLES_OK || PQntuples(res) == 0) {
        fprintf(stderr, "Failed to completely delete document: %s", PQerrorMessage(conn));
        PQclear(res);
        return false;
    }

    printf("Document permanently deleted from database.\n");
    PQclear(res);
    return true;
}

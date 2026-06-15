#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "database.h"
#include "document.h"

int main(int argc, char *argv[]) {
    const char* conninfo = "host=localhost port=5434 dbname=document_db user=admin password=adminpassword";
    
    PGconn* conn = db_connect(conninfo);
    if (conn == NULL) {
        return 1;
    }

    if (argc > 1) {
        if (strcmp(argv[1], "create") == 0 && argc >= 5) {
            Documento novo;
            memset(&novo, 0, sizeof(Documento));
            strncpy(novo.nome, argv[2], sizeof(novo.nome));
            strncpy(novo.tipo, argv[3], sizeof(novo.tipo));
            strncpy(novo.responsavel, argv[4], sizeof(novo.responsavel));
            if (argc >= 6) strncpy(novo.descricao, argv[5], sizeof(novo.descricao));
            
            create_document(conn, &novo);
        } 
        else if (strcmp(argv[1], "list") == 0) {
            list_active_documents(conn);
        }
        else if (strcmp(argv[1], "get") == 0 && argc >= 3) {
            int id = atoi(argv[2]);
            Documento doc;
            if (get_document(conn, id, &doc)) {
                printf("\nDocumento Selecionado:\n");
                printf("ID: %d | Nome: %s | Tipo: %s | Resp: %s | Desc: %s\n\n", 
                        doc.id, doc.nome, doc.tipo, doc.responsavel, doc.descricao);
            }
        }
        else if (strcmp(argv[1], "update") == 0 && argc >= 5) {
            int id = atoi(argv[2]);
            Documento doc_up;
            memset(&doc_up, 0, sizeof(Documento));
            strncpy(doc_up.nome, argv[3], sizeof(doc_up.nome));
            strncpy(doc_up.responsavel, argv[4], sizeof(doc_up.responsavel));
            
            update_document(conn, id, &doc_up);
        }
        else if (strcmp(argv[1], "delete") == 0 && argc >= 3) {
            int id = atoi(argv[2]);
            soft_delete_document(conn, id);
        }
        else {
            printf("Comando invalido ou argumentos insuficientes.\n");
            printf("Uso:\n");
            printf("  create <nome> <tipo> <responsavel> [descricao]\n");
            printf("  list\n");
            printf("  get <id>\n");
            printf("  update <id> <novo_nome> <novo_responsavel>\n");
            printf("  delete <id>\n");
        }
    } else {
        printf("--- Document CRUD System (Demo Mode) ---\n");
        PGresult* res_reset = PQexec(conn, "TRUNCATE TABLE documento RESTART IDENTITY");
        if (PQresultStatus(res_reset) == PGRES_COMMAND_OK) {
            printf("\n[Banco de dados limpo para o inicio do modo Demo]\n");
        }
        PQclear(res_reset);

    printf("\n[1] Creating a new document...\n");
    Documento novo_doc;
    memset(&novo_doc, 0, sizeof(Documento));
    strcpy(novo_doc.nome, "Contrato_Admissao");
    strcpy(novo_doc.tipo, "PDF");
    strcpy(novo_doc.responsavel, "Carlos Mendes (RH)");
    strcpy(novo_doc.descricao, "Contrato de trabalho e plano de beneficios.");
    strcpy(novo_doc.data_vencimento, "2026-12-31 23:59:59"); 

    create_document(conn, &novo_doc);
    
    Documento doc2;
    memset(&doc2, 0, sizeof(Documento));
    strcpy(doc2.nome, "Exame_Admissional_ASO");
    strcpy(doc2.tipo, "PDF");
    strcpy(doc2.responsavel, "Dra. Ana Costa");
    create_document(conn, &doc2);

    printf("\n[2] Listing all active documents...\n");
    list_active_documents(conn);

    printf("\n[3] Updating Document ID 1...\n");
    Documento doc_update;
    memset(&doc_update, 0, sizeof(Documento));
    strcpy(doc_update.nome, "Contrato_Admissao_Assinado");
    strcpy(doc_update.responsavel, "Carlos Mendes (Validado)");
    update_document(conn, 1, &doc_update);

    printf("\n[Listing again to check updates]\n");
    list_active_documents(conn);

    printf("\n[4] Soft Deleting Document ID 1...\n");
    soft_delete_document(conn, 1);

    printf("\n[Listing again to confirm soft deletion]\n");
    list_active_documents(conn);

        printf("\n[Attempting to retrieve deleted document ID 1]\n");
        Documento teste;
        if (get_document(conn, 1, &teste)) {
            printf("Achou: %s\n", teste.nome);
        } else {
            printf("Correto: Nao foi possivel acessar arquivo deletado via interface padrao.\n");
        }
    }

    db_disconnect(conn);
    
    return 0;
}

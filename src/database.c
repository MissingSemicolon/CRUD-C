#include <stdio.h>
#include <stdlib.h>
#include "database.h"

PGconn* db_connect(const char* conninfo) {
    PGconn* conn = PQconnectdb(conninfo);

    if (PQstatus(conn) != CONNECTION_OK) {
        fprintf(stderr, "Connection to database failed: %s", PQerrorMessage(conn));
        PQfinish(conn);
        return NULL;
    }

    printf("Successfully connected to the database.\n");
    return conn;
}

void db_disconnect(PGconn* conn) {
    if (conn != NULL) {
        PQfinish(conn);
        printf("Disconnected from the database.\n");
    }
}

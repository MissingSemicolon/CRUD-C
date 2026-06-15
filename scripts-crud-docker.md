```bash
docker exec -it doc_crud_app ./crud_docs.exe create "Carteira_Habilitacao" "PDF" "Bruno Henrique" "Carteira de Habilitação"
```

```bash
docker exec -it doc_crud_app ./crud_docs.exe list
```

```bash
docker exec -it doc_crud_app ./crud_docs.exe get 1
```

```bash
docker exec -it doc_crud_app ./crud_docs.exe update 1 "Documento_RG" "Arrascaeta"
```

```bash
docker exec -it doc_crud_app ./crud_docs.exe list
```

```bash
docker exec -it doc_crud_app ./crud_docs.exe delete 2
```

# Relatório Técnico: Implementação de um CRUD de Documentos utilizando C e PostgreSQL

## 1. Introdução
Este documento detalha o desenvolvimento de uma aplicação de gerenciamento de documentos, aplicando os conceitos de *Create, Read, Update, Delete* (CRUD). O objetivo principal é fornecer uma plataforma em linha de comando, desenvolvida na linguagem **C**, capaz de executar as operações interagindo com um banco de dados relacional **PostgreSQL**, estruturado com auxílio da arquitetura de migrações oferecida pelo **Prisma**. Devido à necessidade de isolamento e facilidade na reprodução do ambiente, todo o armazenamento é orquestrado através do **Docker**. 

## 2. Tecnologias Adotadas
* **Linguagem C**: Utilizada como base computacional. Fornece eficiência extrema devido à proximidade de baixo nível com a máquina. Conecta-se ao banco através da biblioteca robusta `libpq`.
* **PostgreSQL 15**: Gerenciador de Banco de Dados Relacional. A escolha pauta-se nos seus algoritmos excepcionais de leitura/escrita e rigor analítico com ACID.
* **Docker Compose**: Abstração de ambiente. Garante que qualquer acadêmico consiga instanciar os requerimentos e o banco de dados livre de conflitos com sua máquina matriz.
* **Prisma**: Atua estritamente na fase de Arquitetura de Dados (Data Definition Language - DDL). Ele fornece uma modelagem declarativa fácil de auditar por conta de seu `schema.prisma`. 

## 3. Modelo de Entidade e Relacionamento (MER)
A tabela estrutural definida (`Documento`) aborda todas as facetas do ciclo de vida de um arquivo eletrônico no meio corporativo. Seus atributos consistem em:

- `id`: Identificador primário, numérico e autoincremental.
- `nome`: Título ou nomeação do arquivo (Max. 255 caract.).
- `tipo`: Extensão descritiva (PDF, PNG, DOCX, C, etc..)
- `responsavel`: Autor ou encarregado pela submissão do documento.
- `data_insercao`: `DateTime` contendo o momento inicial da submissão.
- `data_atualizacao`: `DateTime` contendo cronologicamente a última alteração por *UPDATE*.
- `data_vencimento`: Campo Opcional indicando a data de prescrição do documento.
- `data_remocao`: Campo populado *apenas* se o documento for excluído (Soft Delete).
- `descricao`: Extensão textual livre para justificação ou detalhamento do documento.
- `ativo`: Booleano padronizado em `true`. Fundamental na Deleção Lógica.

## 4. Práticas Arquiteturais
* **Separação de Preocupações (SoC)**: O projeto separa nitidamente o controle da infraestrutura de Dados (`database.c`/`.h`) da regra de negócio explícita do Documento (`document.c`/`.h`). O `main.c` se encarrega exclusivamente da demonstração do caso de uso.
* **Deleção Lógica (Soft Delete)**: Arquivos co-relatos dentro de um escopo acadêmico/corporativo raramente devem ser removidos permanentemente. Foi programada uma função abstrata `soft_delete_document` que atualizará o campo `ativo` para falso e registrará o momento exato em `data_remocao`. As consultas subsequentes na API (`get_document` e `list_active_documents`) excluem nativamente (via cláusula WHERE) quaisquer blocos não ativos na árvore, preservando a imutabilidade do histórico. 

## 5. Manuais Práticos de Implantação e Compilação

Para reproduzir este software em um avaliador, os passos seguem a seguinte rígida sintaxe:

### Passo 1: Construção do Ambiente (Banco de Dados)
Na raiz do código do projeto construído, instancie o servidor via Docker:
```bash
docker-compose up -d
```
> Nota: Este comando habilitará de forma silenciosa porta 5432. 

### Passo 2: Estruturação das Tabelas
Garanta o NodeJS instalado para acionar o Prisma CLI e migrar o banco:
```bash
npm install prisma --save-dev
npx prisma db push
```
> O comando traduzirá perfeitamente a leitura do `.prisma` em Queries Postgres inseridas sob a camada do Docker. 

### Passo 3: Compilação 
É requerido um ambiente prévio como *MinGW* no Windows ou *GCC* usual para ambientes unix. Para a correta tradução das dependências (notoriamente a `libpq` global contida nas instâncias de instalação C do banco), utilize o ambiente via GNU Make:

```bash
make
```

### Passo 4: Operação Mestre
Inicie efetivamente a aplicação binária originada com as rotinas completas:
```bash
./crud_docs.exe
```

## 6. Conclusões Acadêmicas
A abordagem elaborada consolida fortes paralelos práticos entre programação sistêmica procedimental e arquiteturas modernas do Backend escalável (Docker + ORMs Estruturais). As rotinas propostas foram aprovadas sob testes intrínsecos no `main.c` confirmando todas as propostas da requisição acadêmica.

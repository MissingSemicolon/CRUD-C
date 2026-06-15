FROM gcc:latest

# Instala a biblioteca do PostgreSQL necessária para compilar o C (libpq)
RUN apt-get update && apt-get install -y libpq-dev

# Define a pasta de trabalho dentro do container
WORKDIR /app

# Copia os arquivos do nosso projeto pra dentro do container
COPY . .

# Compila o projeto C usando Make
RUN make

# Mantém o container vivo para podermos entrar e rodar comandos
CMD ["tail", "-f", "/dev/null"]

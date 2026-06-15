# Cria as pastas se não existirem
If (!(Test-Path "obj")) { New-Item -ItemType Directory -Force -Path "obj" | Out-Null }

Write-Host "Compilando database.c..."
gcc -I"C:/Program Files/PostgreSQL/15/include" -c src/database.c -o obj/database.o

Write-Host "Compilando document.c..."
gcc -I"C:/Program Files/PostgreSQL/15/include" -c src/document.c -o obj/document.o

Write-Host "Compilando main.c..."
gcc -I"C:/Program Files/PostgreSQL/15/include" -c src/main.c -o obj/main.o

Write-Host "Gerando executavel..."
gcc -o crud_docs.exe obj/database.o obj/document.o obj/main.o -L"C:/Program Files/PostgreSQL/15/lib" -lpq

Write-Host "Compilado com sucesso! Execute com ./crud_docs.exe"

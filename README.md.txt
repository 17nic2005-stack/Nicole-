# Sistema di Gestione Spese Personali (C++ & SQLite)

Applicazione a riga di comando in C++17 collegata a un database relazionale SQLite per la gestione delle categorie, l'inserimento delle spese, la definizione di budget mensili e la consultazione di report.

## Struttura del progetto

- src/main.cpp: codice sorgente dell'applicazione in C++ con menu interattivo (voci 1-5) e sottomenu di report.
- sql/database.sql: script SQL per la creazione delle tabelle (categorie, spese, budget_mensili), dei vincoli (PRIMARY KEY, FOREIGN KEY, CHECK, UNIQUE, NOT NULL) e dei dati iniziali.
- spese.db: database SQLite generato da sql/database.sql.
- demo/demo_video.mov: video dimostrativo dell'esecuzione del programma.

## Compilazione ed esecuzione

Dalla cartella principale del progetto (PersonalExpenseSystem):

rm -f spese.db && sqlite3 spese.db < sql/database.sql
clang++ -std=c++17 src/main.cpp -lsqlite3 -o src/main
./src/main

## Funzionalità principali

1. Gestione Categorie: aggiunta di nuove categorie evitando duplicati.
2. Inserisci Spesa: registrazione di una spesa con data (YYYY-MM-DD), importo positivo, categoria esistente e descrizione facoltativa.
3. Definisci Budget Mensile: impostazione o aggiornamento del budget mensile (YYYY-MM) per categoria.
4. Visualizza Report:
   - Totale spese per categoria
   - Spese mensili vs budget (con indicazione NEI LIMITI o SUPERAMENTO BUDGET)
   - Elenco completo delle spese ordinate per data
5. Esci: chiusura sicura della connessione al database e del programma.
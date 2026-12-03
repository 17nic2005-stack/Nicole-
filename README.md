# PersonalExpenseSystem

Applicazione console in C++ con database SQLite per la gestione delle spese personali, delle categorie e dei budget mensili.

## Funzionalità principali
- Menu interattivo da terminale per gestire le operazioni quotidiane.
- Gestione delle categorie di spesa e dei budget mensili.
- Registrazione e consultazione delle spese collegate alle categorie tramite vincoli di integrità nel database.
- Salvataggio persistente dei dati su database SQLite (`spese.db`).

## Struttura del repository
- `src/main.cpp`: codice sorgente dell'applicazione in C++.
- `sql/database.sql`: script SQL per la creazione delle tabelle (`categorie`, `spese`, `budget_mensili`) e dei relativi vincoli (`PRIMARY KEY`, `FOREIGN KEY`, `CHECK`, `UNIQUE`, `NOT NULL`).
- `spese.db`: file del database SQLite.
- `README.md`: documentazione del progetto.

## Compilazione ed esecuzione (da terminale)
Esempio di compilazione collegando la libreria SQLite3:

g++ src/main.cpp -lsqlite3 -o src/main
./src/main

## Video dimostrativo
Il video dimostrativo (`demo_video.mov`) è disponibile nella sezione **Releases** di questo repository.

## Autrice
Nicole Patelli — Elaborato universitario di informatica.

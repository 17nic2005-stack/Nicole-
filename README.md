PersonalExpenseSystem
Applicazione console interattiva in C++ con database relazionale SQLite per la gestione delle spese personali, delle categorie, dei budget mensili e dei report.
Requisiti per l'esecuzione
Compilatore: C++ compatibile con C++17 o superiore (es. g++).
Librerie standard C++: <iostream>, <string>, <iomanip>, <limits>, <cstdlib>.
Libreria database: sqlite3 (<sqlite3.h> e collegamento con -lsqlite3) per la gestione del database SQLite.
Funzionalità dell'applicazione
Menu principale interattivo: implementato su console tramite cout, cin, switch e ciclo iterativo fino alla scelta di uscita, con gestione delle scelte non valide.
Modulo 1 — Gestione Categorie: inserimento di nuove categorie con controllo di nome non vuoto, verifica dell'esistenza tramite query SQL e salvataggio.
Modulo 2 — Inserimento Spese: registrazione di una spesa (data YYYY-MM-DD, importo, categoria, descrizione facoltativa) con validazione dell'importo (> 0), controllo dell'esistenza della categoria e inserimento tramite vincoli di integrità nel database.
Modulo 3 — Budget Mensile: definizione/aggiornamento del limite di spesa mensile (YYYY-MM) per una categoria con importo maggiore di zero e verifica della categoria.
Modulo 4 — Visualizzazione Report (sottomenu con switch):
Totale spese per categoria.
Spese mensili vs budget (con calcolo SQL e confronto tramite if / else).
Elenco completo delle spese ordinate per data.
Ritorno al menu principale.
Salvataggio persistente dei dati su database SQLite (spese.db).
Struttura del repository
src/main.cpp: codice sorgente completo dell'applicazione console in C++.
sql/database.sql: script SQL con istruzioni CREATE TABLE, vincoli (PRIMARY KEY, FOREIGN KEY, CHECK, UNIQUE, NOT NULL) e INSERT di dati di esempio.
spese.db: file del database SQLite.
README.md: documentazione e istruzioni di compilazione ed esecuzione.
Istruzioni di compilazione ed esecuzione
Compilazione: apri il terminale nella cartella principale del repository e compila src/main.cpp collegando la libreria SQLite3:
g++ -std=c++17 src/main.cpp -lsqlite3 -o src/main
Avvio del programma: esegui l'applicazione da terminale con il comando:
./src/main
Video dimostrativo
Il video dimostrativo del funzionamento del programma (demo_video.mov — avvio, utilizzo del menu, inserimento dati e generazione report) è disponibile nella sezione Releases di questo repository.
Autrice
Nicole Patelli — Elaborato universitario di informatica.

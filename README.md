PersonalExpenseSystem
Applicazione console interattiva in C++ con database relazionale SQLite per la gestione delle spese personali, delle categorie, dei budget mensili e dei report.   
image_571960.jpg
+ 2
Requisiti per l'esecuzione
Compilatore: C++ compatibile con C++17 o superiore (es. g++).
Librerie standard C++: <iostream>, <string>, <iomanip>, <limits>, <cstdlib>.
Libreria database: sqlite3 (<sqlite3.h> e collegamento con -lsqlite3) per la gestione del database SQLite.   
image_571960.jpg
+ 1
Funzionalità dell'applicazione
Menu principale interattivo: implementato su console tramite cout, cin, switch e ciclo iterativo fino alla scelta di uscita, con gestione delle scelte non valide.   
image_571967.jpg
+ 1
Modulo 1 — Gestione Categorie: inserimento di nuove categorie con controllo di nome non vuoto, verifica dell'esistenza tramite query SQL e salvataggio.   
image_571985.jpg
+ 1
Modulo 2 — Inserimento Spese: registrazione di una spesa (data YYYY-MM-DD, importo, categoria, descrizione facoltativa) con validazione dell'importo (> 0), controllo dell'esistenza della categoria e inserimento tramite vincoli di integrità nel database.   
image_5719a3.jpg
+ 1
Modulo 3 — Budget Mensile: definizione/aggiornamento del limite di spesa mensile (YYYY-MM) per una categoria con importo maggiore di zero e verifica della categoria.   
image_5719dc.jpg
Modulo 4 — Visualizzazione Report (sottomenu con switch):
Totale spese per categoria.   
image_5719fe.jpg
Spese mensili vs budget (con calcolo SQL e confronto tramite if / else).   
image_5719fe.jpg
+ 1
Elenco completo delle spese ordinate per data.   
image_5719fe.jpg
+ 1
Ritorno al menu principale.   
image_5719fe.jpg
Salvataggio persistente dei dati su database SQLite (spese.db).   
IMG_8445.png
+ 1
Struttura del repository
src/main.cpp: codice sorgente completo dell'applicazione console in C++.   
image_55aa3c.jpg
+ 1
sql/database.sql: script SQL con istruzioni CREATE TABLE, vincoli (PRIMARY KEY, FOREIGN KEY, CHECK, UNIQUE, NOT NULL) e INSERT di dati di esempio.   
image_55aa3c.jpg
+ 2
spese.db: file del database SQLite.   
image_55aa3c.jpg
+ 1
README.md: documentazione e istruzioni di compilazione ed esecuzione.   
IMG_8445.png
+ 1
Istruzioni di compilazione ed esecuzione
1. Compilazione
Apri il terminale nella cartella principale del repository e compila src/main.cpp collegando la libreria SQLite3:
g++ -std=c++17 src/main.cpp -lsqlite3 -o src/main
2. Avvio del programma
Esegui l'applicazione da terminale con il comando:
./src/main
Video dimostrativo
Il video dimostrativo del funzionamento del programma (demo_video.mov — avvio, utilizzo del menu, inserimento dati e generazione report) è disponibile nella sezione Releases di questo repository.   
IMG_8445.png
+ 1
Autrice
Nicole Patelli — Elaborato universitario di informatica.

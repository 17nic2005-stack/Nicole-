CREATE TABLE IF NOT EXISTS categorie (
    id INTEGER PRIMARY KEY AUTOINCREMENT,
    nome TEXT NOT NULL UNIQUE CHECK (length(trim(nome)) > 0)
);

CREATE TABLE IF NOT EXISTS spese (
    id INTEGER PRIMARY KEY AUTOINCREMENT,
    data_spesa TEXT NOT NULL CHECK (length(data_spesa) = 10),
    importo REAL NOT NULL CHECK (importo > 0),
    categoria_id INTEGER NOT NULL,
    descrizione TEXT,
    FOREIGN KEY (categoria_id) REFERENCES categorie(id)
);

CREATE TABLE IF NOT EXISTS budget_mensili (
    id INTEGER PRIMARY KEY AUTOINCREMENT,
    mese TEXT NOT NULL CHECK (length(mese) = 7),
    categoria_id INTEGER NOT NULL,
    importo_budget REAL NOT NULL CHECK (importo_budget > 0),
    UNIQUE (mese, categoria_id),
    FOREIGN KEY (categoria_id) REFERENCES categorie(id)
);

INSERT OR IGNORE INTO categorie (nome) VALUES ('Alimentari'), ('Trasporti'), ('Svago');

INSERT INTO spese (data_spesa, importo, categoria_id, descrizione)
SELECT '2025-01-10', 45.50, id, 'Spesa supermercato' FROM categorie WHERE nome = 'Alimentari';

INSERT INTO spese (data_spesa, importo, categoria_id, descrizione)
SELECT '2025-01-15', 25.00, id, 'Pranzo' FROM categorie WHERE nome = 'Alimentari';

INSERT INTO spese (data_spesa, importo, categoria_id, descrizione)
SELECT '2025-01-20', 38.00, id, 'Abbonamento' FROM categorie WHERE nome = 'Trasporti';

INSERT OR IGNORE INTO budget_mensili (mese, categoria_id, importo_budget)
SELECT '2025-01', id, 60.00 FROM categorie WHERE nome = 'Alimentari';

INSERT OR IGNORE INTO budget_mensili (mese, categoria_id, importo_budget)
SELECT '2025-01', id, 50.00 FROM categorie WHERE nome = 'Trasporti';
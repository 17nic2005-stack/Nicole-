#include <iostream>
#include <iomanip>
#include <string>
#include <sqlite3.h>

using namespace std;

static bool eseguiSQL(sqlite3* db, const string& sql) {
    char* errMsg = nullptr;
    int rc = sqlite3_exec(db, sql.c_str(), nullptr, nullptr, &errMsg);
    if (rc != SQLITE_OK) {
        cerr << "Errore SQL: " << (errMsg ? errMsg : "sconosciuto") << "\n";
        if (errMsg) sqlite3_free(errMsg);
        return false;
    }
    return true;
}

static bool categoriaEsiste(sqlite3* db, const string& nomeCat, int& outId) {
    const char* sql = "SELECT id FROM categorie WHERE nome = ?;";
    sqlite3_stmt* stmt = nullptr;
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) != SQLITE_OK) return false;
    sqlite3_bind_text(stmt, 1, nomeCat.c_str(), -1, SQLITE_TRANSIENT);
    bool trovata = false;
    if (sqlite3_step(stmt) == SQLITE_ROW) {
        outId = sqlite3_column_int(stmt, 0);
        trovata = true;
    }
    sqlite3_finalize(stmt);
    return trovata;
}

static void gestioneCategorie(sqlite3* db) {
    cin.ignore(10000, '\n');
    string nome;
    cout << "Inserisci il nome della categoria: ";
    getline(cin, nome);

    if (nome.empty()) {
        cout << "Errore: il nome della categoria non puo' essere vuoto.\n";
        return;
    }

    int idDummy = 0;
    if (categoriaEsiste(db, nome, idDummy)) {
        cout << "La categoria esiste gia'.\n";
        return;
    }

    const char* sql = "INSERT INTO categorie (nome) VALUES (?);";
    sqlite3_stmt* stmt = nullptr;
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) == SQLITE_OK) {
        sqlite3_bind_text(stmt, 1, nome.c_str(), -1, SQLITE_TRANSIENT);
        if (sqlite3_step(stmt) == SQLITE_DONE) {
            cout << "Categoria inserita correttamente.\n";
        } else {
            cout << "Errore durante l'inserimento della categoria.\n";
        }
    }
    sqlite3_finalize(stmt);
}

static void inserisciSpesa(sqlite3* db) {
    string data, categoria, descrizione;
    double importo = 0.0;

    cout << "Data (YYYY-MM-DD): ";
    cin >> data;
    cout << "Importo: ";
    cin >> importo;

    if (cin.fail() || importo <= 0.0) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Errore: l'importo deve essere maggiore di zero.\n";
        return;
    }

    cin.ignore(10000, '\n');
    cout << "Nome della categoria: ";
    getline(cin, categoria);

    int catId = 0;
    if (!categoriaEsiste(db, categoria, catId)) {
        cout << "Errore: la categoria non esiste.\n";
        return;
    }

    cout << "Descrizione (facoltativa): ";
    getline(cin, descrizione);

    const char* sql = "INSERT INTO spese (data_spesa, importo, categoria_id, descrizione) VALUES (?, ?, ?, ?);";
    sqlite3_stmt* stmt = nullptr;
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) == SQLITE_OK) {
        sqlite3_bind_text(stmt, 1, data.c_str(), -1, SQLITE_TRANSIENT);
        sqlite3_bind_double(stmt, 2, importo);
        sqlite3_bind_int(stmt, 3, catId);
        sqlite3_bind_text(stmt, 4, descrizione.c_str(), -1, SQLITE_TRANSIENT);
        if (sqlite3_step(stmt) == SQLITE_DONE) {
            cout << "Spesa inserita correttamente.\n";
        } else {
            cout << "Errore durante l'inserimento della spesa.\n";
        }
    }
    sqlite3_finalize(stmt);
}

static void definisciBudgetMensile(sqlite3* db) {
    string mese, categoria;
    double budget = 0.0;

    cout << "Mese (YYYY-MM): ";
    cin >> mese;
    cin.ignore(10000, '\n');
    cout << "Nome della categoria: ";
    getline(cin, categoria);
    cout << "Importo del budget: ";
    cin >> budget;

    if (cin.fail() || budget <= 0.0) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Errore: il budget deve essere maggiore di zero.\n";
        return;
    }

    int catId = 0;
    if (!categoriaEsiste(db, categoria, catId)) {
        cout << "Errore: la categoria non esiste.\n";
        return;
    }

    const char* sql =
        "INSERT INTO budget_mensili (mese, categoria_id, importo_budget) VALUES (?, ?, ?) "
        "ON CONFLICT(mese, categoria_id) DO UPDATE SET importo_budget = excluded.importo_budget;";
    sqlite3_stmt* stmt = nullptr;
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) == SQLITE_OK) {
        sqlite3_bind_text(stmt, 1, mese.c_str(), -1, SQLITE_TRANSIENT);
        sqlite3_bind_int(stmt, 2, catId);
        sqlite3_bind_double(stmt, 3, budget);
        if (sqlite3_step(stmt) == SQLITE_DONE) {
            cout << "Budget mensile salvato correttamente.\n";
        } else {
            cout << "Errore durante il salvataggio del budget.\n";
        }
    }
    sqlite3_finalize(stmt);
}

static void reportTotalePerCategoria(sqlite3* db) {
    const char* sql =
        "SELECT c.nome, COALESCE(SUM(s.importo), 0.0) "
        "FROM categorie c "
        "LEFT JOIN spese s ON c.id = s.categoria_id "
        "GROUP BY c.id, c.nome "
        "ORDER BY c.nome;";
    sqlite3_stmt* stmt = nullptr;
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) == SQLITE_OK) {
        cout << "\nCategoria        Totale Speso\n";
        cout << "-----------------------------\n";
        cout << fixed << setprecision(2);
        while (sqlite3_step(stmt) == SQLITE_ROW) {
            const unsigned char* cat = sqlite3_column_text(stmt, 0);
            double tot = sqlite3_column_double(stmt, 1);
            cout << left << setw(17) << (cat ? reinterpret_cast<const char*>(cat) : "")
                 << tot << "\n";
        }
    }
    sqlite3_finalize(stmt);
}

static void reportMensiliVsBudget(sqlite3* db) {
    const char* sql =
        "SELECT b.mese, c.nome, b.importo_budget, "
        "COALESCE(SUM(s.importo), 0.0) "
        "FROM budget_mensili b "
        "JOIN categorie c ON b.categoria_id = c.id "
        "LEFT JOIN spese s ON s.categoria_id = b.categoria_id AND substr(s.data_spesa, 1, 7) = b.mese "
        "GROUP BY b.id, b.mese, c.nome, b.importo_budget "
        "ORDER BY b.mese, c.nome;";
    sqlite3_stmt* stmt = nullptr;
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) == SQLITE_OK) {
        cout << fixed << setprecision(2);
        while (sqlite3_step(stmt) == SQLITE_ROW) {
            const unsigned char* mese = sqlite3_column_text(stmt, 0);
            const unsigned char* cat = sqlite3_column_text(stmt, 1);
            double bud = sqlite3_column_double(stmt, 2);
            double speso = sqlite3_column_double(stmt, 3);
            string stato = (speso > bud) ? "SUPERAMENTO BUDGET" : "NEI LIMITI";
            cout << "\nMese: " << (mese ? reinterpret_cast<const char*>(mese) : "") << "\n";
            cout << "Categoria: " << (cat ? reinterpret_cast<const char*>(cat) : "") << "\n";
            cout << "Budget: " << bud << "\n";
            cout << "Speso: " << speso << "\n";
            cout << "Stato: " << stato << "\n";
        }
    }
    sqlite3_finalize(stmt);
}

static void reportElencoSpese(sqlite3* db) {
    const char* sql =
        "SELECT s.data_spesa, c.nome, s.importo, COALESCE(s.descrizione, '') "
        "FROM spese s "
        "JOIN categorie c ON s.categoria_id = c.id "
        "ORDER BY s.data_spesa ASC, s.id ASC;";
    sqlite3_stmt* stmt = nullptr;
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) == SQLITE_OK) {
        cout << "\nData        Categoria        Importo   Descrizione\n";
        cout << "---------------------------------------------------\n";
        cout << fixed << setprecision(2);
        while (sqlite3_step(stmt) == SQLITE_ROW) {
            const unsigned char* data = sqlite3_column_text(stmt, 0);
            const unsigned char* cat = sqlite3_column_text(stmt, 1);
            double imp = sqlite3_column_double(stmt, 2);
            const unsigned char* desc = sqlite3_column_text(stmt, 3);
            cout << left << setw(12) << (data ? reinterpret_cast<const char*>(data) : "")
                 << setw(17) << (cat ? reinterpret_cast<const char*>(cat) : "")
                 << setw(10) << imp
                 << (desc ? reinterpret_cast<const char*>(desc) : "") << "\n";
        }
    }
    sqlite3_finalize(stmt);
}

static void menuReport(sqlite3* db) {
    int sceltaReport = 0;
    do {
        cout << "\nMenu dei Report\n";
        cout << "1. Totale spese per categoria\n";
        cout << "2. Spese mensili vs budget\n";
        cout << "3. Elenco completo delle spese ordinate per data\n";
        cout << "4. Ritorna al menu principale\n";
        cout << "Inserisci la tua scelta: ";
        cin >> sceltaReport;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Scelta non valida. Riprovare.\n";
            continue;
        }

        switch (sceltaReport) {
            case 1:
                reportTotalePerCategoria(db);
                break;
            case 2:
                reportMensiliVsBudget(db);
                break;
            case 3:
                reportElencoSpese(db);
                break;
            case 4:
                break;
            default:
                cout << "Scelta non valida. Riprovare.\n";
                break;
        }
    } while (sceltaReport != 4);
}

int main() {
    sqlite3* db = nullptr;
    if (sqlite3_open("spese.db", &db) != SQLITE_OK) {
        cerr << "Impossibile aprire il database.\n";
        return 1;
    }

    eseguiSQL(db, "PRAGMA foreign_keys = ON;");

    int scelta = 0;
    do {
        cout << "\nSISTEMA SPESE PERSONALI\n";
        cout << "1. Gestione Categorie\n";
        cout << "2. Inserisci Spesa\n";
        cout << "3. Definisci Budget Mensile\n";
        cout << "4. Visualizza Report\n";
        cout << "5. Esci\n";
        cout << "Inserisci la tua scelta: ";
        cin >> scelta;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Scelta non valida. Riprovare.\n";
            continue;
        }

        switch (scelta) {
            case 1:
                gestioneCategorie(db);
                break;
            case 2:
                inserisciSpesa(db);
                break;
            case 3:
                definisciBudgetMensile(db);
                break;
            case 4:
                menuReport(db);
                break;
            case 5:
                cout << "Uscita in corso...\n";
                break;
            default:
                cout << "Scelta non valida. Riprovare.\n";
                break;
        }
    } while (scelta != 5);

    sqlite3_close(db);
    return 0;
}
/*
=================================
PRINCIPALI SCELTE IMPLEMENTATIVE
=================================

1. Architettura OOP ed Incapsulamento:
    - Modello basato sulle classi "Cliente" ed "Interazione" con dati privati ed interfacce pubbliche.
    - Relazione di composizione: ogni oggetto Cliente contiene un contenitore std::vector<Interazione> per la cronologia associata

2. Gestione della memoria e Prestazioni:
    - Uso dei contenitori STL (std::vector) per la gestione dinamica, evitando l'allocazione manuale tramite puntatori raw o l'uso di new/delete
    - Passaggio dei parametri complessi per riferimento costante (const &) per evitare copie superflue in memoria.

3. Robustezza e Validazione Input:
    - Centralizzazione dell'input tramite funzioni di utility per la pulizia del buffer 'std::cin' e la validazione del formato dei dati

4. Persistenza dati e Parsing:
    - Salvataggio e caricamento su file di testo tramite formato formattato (CLIENTE| INTERAZIONE | FINE_CLIENTE)
*/  

#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <sstream>
#include <limits>
#include <cctype>

// ======================================================
// 1. PROTOTIPI DELLA FUNZIONI DI UTILITY E VALIDAZIONE
// ======================================================

int leggi_intero(const std::string& messaggio);
std::string trim(const std::string& str);
std::string to_lower(const std::string& str);
std::string leggi_stringa_valida(const std::string& messaggio, bool opzionale = false);
std::string leggi_data_valida(const std::string& messaggio);
std::string leggi_telefono_valido(const std::string& messaggio, bool opzionale = false);
std::string leggi_tipo_interazione(const std::string& messaggio);


// ======================================================
// 2. DICHIARAZIONI DELLE CLASSI
// ======================================================

class Interazione {

    private:
        std::string tipo;
        std::string data;
        std::string descrizione;

    public:
        Interazione(const std::string& t, const std::string& d,const std::string& _desc);

        void mostra_dettagli() const;
        std::string to_file_format() const;

        std::string get_tipo() const;
        std::string get_data() const;
        std::string get_descrizione() const;
};

class Cliente{

    private:
        int id;
        std::string nome;
        std::string cognome;
        std::string telefono;
        std::vector<Interazione> interazioni;
    
    public:

        Cliente(int id_val, const std::string& n, const std::string& c, const std::string& tel);

        void aggiungi_interazione(const Interazione& interazione);
        void mostra_dati() const;
        void mostra_interazioni() const;

        int get_id() const;
        std::string get_nome() const;
        std::string get_cognome() const;
        std::string get_telefono() const;
        const std::vector<Interazione>& get_interazioni() const;

        void set_nome(const std::string& n);
        void set_cognome(const std::string& c);
        void set_telefono(const std::string& t);
    
};

class CRM{

    private:

        std::vector<Cliente> lista_clienti;
        int prossimo_id;
    
    public:

        CRM();
        
        void aggiungi_cliente(const std::string& nome, const std::string& cognome, const std::string& telefono);
        Cliente* cerca_cliente_per_id(int id);
        void cerca_clienti_per_nome_o_cognome(const std::string& query) const;
        void mostra_tutti_i_clienti() const;
        void modifica_cliente(int id);
        void aggiungi_interazione_a_cliente(int id);
        void elimina_cliente(int id);

        void salva_su_file(const std::string& filename) const;
        void carica_da_file(const std::string& filename);
};


// ======================================================
// 3. MAIN
// ======================================================

int main(){
    
    CRM crm;
    const std::string NOME_FILE = "crm_data.txt";

    crm.carica_da_file(NOME_FILE);

    int scelta = -1;

    while(scelta != 0){
        std::cout << "\n===============================" << std::endl;
        std::cout << "   \nINSURAPRO SOLUTIONS CRM  " << std::endl;
        std::cout << "\n===============================" << std::endl;
        std::cout << "1. Aggiungi cliente" << std::endl;
        std::cout << "2. Visualizza tutti i clienti" << std::endl;
        std::cout << "3. Cerca cliente per nome/cognome" << std::endl;
        std::cout << "4. Modifica dati cliente" << std::endl;
        std::cout << "5. Elimina cliente" << std::endl;
        std::cout << "6. Aggiungi interazione a cliente" << std::endl;
        std::cout << "7. Visualizza interazioni cliente" << std::endl;
        std::cout << "8. Salva dati su file" << std::endl;
        std::cout << "\n0. Esci" << std::endl;

        scelta = leggi_intero("\nScelta: ");

        switch (scelta) {
            
            case 1: {
                std::string n = leggi_stringa_valida("Nome: ");
                std::string c = leggi_stringa_valida("Cognome: ");
                std::string t = leggi_telefono_valido("Telefono: ");
                crm.aggiungi_cliente(n,c,t);
                break;
            }
            case 2:
                crm.mostra_tutti_i_clienti();
                break;
            
            case 3: {
                std::string q = leggi_stringa_valida("\nInserisci nome o cognome del cliente da cercare: ");
                crm.cerca_clienti_per_nome_o_cognome(q);
                break;
            }
            case 4: {
                int id = leggi_intero("\nInserisci ID del cliente da modificare: ");
                crm.modifica_cliente(id);
                break;
            }
            case 5: { 
                int id = leggi_intero("\nInserisci ID del cliente da eliminare: ");
                crm.elimina_cliente(id);
                break;
            }
            case 6: {
                int id = leggi_intero("\nInserisci ID del cliente: ");
                crm.aggiungi_interazione_a_cliente(id);
                break;
            }
            case 7: {
                int id = leggi_intero("\nInserisci ID del cliente: ");
                Cliente* c = crm.cerca_cliente_per_id(id);
                if (c != nullptr){
                    c->mostra_interazioni();
                } else {
                    std::cout << "\nErrore: Cliente con ID " << id << " non trovato." << std::endl;
                }
                break;
            }
            case 8: 
                crm.salva_su_file(NOME_FILE);
                break;
            case 0: 
               crm.salva_su_file(NOME_FILE);
               std::cout << "\nChiusura del programma e salvataggio completati." << std::endl;
               break;
            default:
                std::cout << "\nOpzione non valida." << std::endl;
        }
    }
    return 0;
}


// ======================================================
// 4. UTILITY E VALIDAZIONE INPUT
// ======================================================

int leggi_intero(const std::string& messaggio){

    int valore;

    while(true) {
        std::cout << messaggio;
        if (std::cin >> valore) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return valore;
        } else {
            std::cout << "\nErrore: Inserisci un numero intero valido!" << std::endl;
            std::cin.clear(); 
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }
    }
}

std::string trim(const std::string& str) {
    size_t start = str.find_first_not_of(" \t\n\r");
    if (start == std::string::npos) return ""; // stringa composta solo da spazi
    size_t end = str.find_last_not_of(" \t\n\r");
    return str.substr(start, end - start + 1);
}

std::string to_lower(const std::string& str){

    std::string risultato = str;
    for (char& c : risultato){
        c = std::tolower(static_cast<unsigned char>(c)); // casting per evitare comportamenti indefiniti
    }
    return risultato;
}

/*
Validazione centralizzata:
Normalizzazione stringhe tramite rimozione di spazi iniziali e finali prima di ogni controllo.
Garantisce che tutti i dati registrati negli oggetti siano salvati già puliti.
*/

std::string leggi_stringa_valida(const std::string& messaggio, bool opzionale){

    std::string input;

    while (true) {
        std::cout << messaggio;
        std::getline(std::cin, input);
        
        std::string pulita = trim(input);

        if(pulita.empty()){
            if(opzionale) return "";
            std::cout << "\nErrore: Il campo non può essere vuoto." << std::endl;
            continue;
        }
        
        if(pulita.find('|') != std::string::npos){ //perchè | è usato come separatore nel file di salvataggio
            std::cout << "\nErrore: Il testo non può contenere il carattere '|'." << std::endl;
            continue;
        }

        return pulita;
    }
}

// Controllo formato corretto data DD-MM-YYYY
bool valida_formato_data(const std::string& data){

    if (data.length() != 10) return false;
    if (data[2] != '-' || data[5] != '-') return false;

    for (int i = 0; i < 10; i++){
        if (i == 2 || i == 5) continue;
        if (!std::isdigit(data[i])) return false;
    }
    return true;
}

std::string leggi_data_valida(const std::string& messaggio){

    while(true) {
        std::string input = leggi_stringa_valida (messaggio, false);
        if (valida_formato_data(input)) {
            return input;
        }
        std::cout << "\nErrore: Formato data non valido. Usa DD-MM-YYYY." << std::endl;
    }
}

// Controllo del numero di telefono
bool valida_formato_telefono(const std::string& telefono){

    if (telefono.length() != 10) return false;

    for (char c : telefono){
        if (!std::isdigit(static_cast<unsigned char>(c))) {
            return false;
        }
    }
    return true;
}

std::string leggi_telefono_valido(const std::string& messaggio, bool opzionale){

    while (true){

        std::string input = leggi_stringa_valida(messaggio,opzionale);
        if(opzionale && input.empty()) return "";
        if (valida_formato_telefono(input)) return input;
        std::cout << "\nErrore: Numero di telefono non valido. Deve essere composto da esattamente 10 cifre." << std::endl;
    }
}

std::string leggi_tipo_interazione(const std::string& messaggio){

    std::string prompt = messaggio + " (Appuntamento/Contratto/Telefonata/Email/Assistenza/Altro): ";

    while (true){
        
        std::string input = leggi_stringa_valida(prompt, false);
        std::string input_lower = to_lower(input);

        if (input_lower == "appuntamento") return "Appuntamento";
        if (input_lower == "contratto") return "Contratto";
        if (input_lower == "telefonata") return "Telefonata";
        if (input_lower == "email") return "Email";
        if (input_lower == "assistenza") return "Assistenza";
        if (input_lower == "altro") return "Altro";

        std::cout << "\nErrore: Tipo non valido. Inserisci una delle opzioni elencate." << std::endl;
    }
}


// ======================================================
// 5. IMPLEMENTAZIONE METODI CLASSE INTERAZIONE 
// ======================================================

Interazione::Interazione(const std::string& t, const std::string& d, 

    const std::string& desc): tipo(t), data(d), descrizione(desc) {}

void Interazione::mostra_dettagli() const {

    std::cout << " - [" << data << "] (" << tipo << "): " << descrizione << std::endl;

}

std::string Interazione::to_file_format() const{

    return "INTERAZIONE|" + tipo + "|" + data + "|" + descrizione;

}

std::string Interazione::get_tipo() const { return tipo; }
std::string Interazione::get_data() const { return data; }
std::string Interazione::get_descrizione() const { return descrizione; }


// ======================================================
// 6. IMPLEMENTAZIONE METODI CLASSE CLIENTE 
// ======================================================

Cliente::Cliente(int id_val, const std::string& n, const std::string& c, 

    const std::string& tel): id(id_val), nome(n), cognome(c), telefono(tel){}

    void Cliente::aggiungi_interazione(const Interazione& interazione){

        interazioni.push_back(interazione);

    }


    void Cliente::mostra_dati() const{

        std::cout << "ID: " << id << " | " << nome << " " << cognome
                  << " | Tel: " << telefono 
                  << " | Interazioni: " << interazioni.size() << std::endl;

    }

    void Cliente::mostra_interazioni() const{

        std::cout << "\n-- Storico interazioni per " << nome << " " << cognome 
                  << " (ID: "<< id << ") ---" << std::endl;

        if (interazioni.empty()){

            std::cout << "\n Nessuna interazione registrata." << std::endl;
            return;
        } 

        for (const auto& i : interazioni){

            i.mostra_dettagli();
        }
    }

    int Cliente::get_id() const { return id; }
    std::string Cliente::get_nome() const { return nome; }
    std::string Cliente::get_cognome() const { return cognome; }
    std::string Cliente::get_telefono() const { return telefono; }
    const std::vector<Interazione>& Cliente::get_interazioni() const { return interazioni; }

    void Cliente::set_nome(const std::string& n) { nome = n; }
    void Cliente::set_cognome(const std::string& c) { cognome = c; }
    void Cliente::set_telefono(const std::string& t) { telefono = t; }


// ======================================================
// 7. IMPLEMENTAZIONE METODI CLASSE CRM
// ======================================================

CRM::CRM() : prossimo_id(1) {}

void CRM::aggiungi_cliente(const std::string& nome, 
    const std::string& cognome, const std::string& telefono){
        //emplace_back costruisce l'oggetto Cliente in memoria evitando copie
        lista_clienti.emplace_back(prossimo_id++, nome, cognome, telefono);

        std::cout << "\nCliente aggiunto con successo! ID: " << (prossimo_id - 1) << std::endl;
    }

    Cliente* CRM::cerca_cliente_per_id(int id){

        for (auto& c : lista_clienti) {

            if (c.get_id() == id) return &c;

        }

        return nullptr;
    }

    
void CRM::cerca_clienti_per_nome_o_cognome (const std::string& query) const{

    bool trovato = false;

    std::cout << "\n--- Risultati ricerca per '" << query << "' ---" << std::endl;

    std::string query_lower = to_lower(query);

    for (const auto& c: lista_clienti) {

        std::string nome_lower = to_lower(c.get_nome());
        std::string cognome_lower = to_lower(c.get_cognome());
        
        //confronto case-insensitive attraverso l'utilizzo di sottostringhe
        if (nome_lower.find(query_lower) != std::string::npos ||
            cognome_lower.find(query_lower) != std::string::npos){
            c.mostra_dati();
            trovato = true;
            }
    }

    if (!trovato) std::cout << "\nNessun cliente trovato." << std::endl;
}

void CRM::mostra_tutti_i_clienti() const {

    std::cout << "\n--- Elenco Clienti (" << lista_clienti.size() << ") ---" << std::endl;

    if (lista_clienti.empty()){
        std::cout << "\nNessun cliente presente nel sistema. " << std::endl;
        return;
    }

    for (const auto& c : lista_clienti) c.mostra_dati();
}

void CRM::modifica_cliente(int id) {

    Cliente* c = cerca_cliente_per_id(id);

    if (c == nullptr){

        std::cout << "\nErrore: Cliente ID " << id << " non trovato." << std::endl;
        return;
    }

    std::cout << "\nPremi Invio per lasciare inalterato il valore attuale" << std::endl;
    std::string n = leggi_stringa_valida("Nuovo nome (attuale: " + c->get_nome() + "): ", true);
    std::string cog = leggi_stringa_valida("Nuovo cognome (attuale: " + c->get_cognome() + "): ", true);
    std::string t = leggi_telefono_valido("Nuovo telefono (attuale: " + c->get_telefono() + "): ", true);
    
    if(!n.empty()) c->set_nome(n);
    if(!cog.empty()) c->set_cognome(cog);
    if(!t.empty()) c->set_telefono(t);

    std::cout << "\nDati aggiornati." << std::endl;
}

void CRM::aggiungi_interazione_a_cliente(int id){

    Cliente* c = cerca_cliente_per_id(id);

    if (c == nullptr){

        std::cout << "\nErrore: Cliente con ID " << id << " non trovato." << std::endl;
        return;    
    }

    std::string tipo = leggi_tipo_interazione("Tipo di contatto");
    std::string data = leggi_data_valida("Data contatto (DD-MM-YYYY): ");
    std::string desc = leggi_stringa_valida("Descrizione: ");
    c->aggiungi_interazione(Interazione(tipo, data, desc));
    std::cout << "\nInterazione aggiunta con successo. " << std::endl; 
}

void CRM::elimina_cliente(int id) {

    for (auto it = lista_clienti.begin(); it != lista_clienti.end(); ++it){

        if (it->get_id() == id){
            lista_clienti.erase(it);
            std::cout << "\nCliente con ID " << id << " eliminato." << std::endl;
            return;
        }
    }

    std::cout << "\nErrore: Cliente con ID " << id << " non trovato." << std::endl;
}

void CRM::salva_su_file(const std::string& filename) const {

    std::ofstream file(filename);

    if (!file.is_open()){

        std::cout << "\nErrore nell'apertura del file per il salvataggio!" << std::endl;
        return;
    }

    for (const auto& c : lista_clienti) {

        file << "CLIENTE|" << c.get_id() << "|" << c.get_nome() << "|"
             << c.get_cognome() << "|" << c.get_telefono() << "\n";

        for (const auto& i : c.get_interazioni()) {

            file << i.to_file_format() << "\n";
        }

        file << "FINE_CLIENTE\n";
    }

    file.close();

    std::cout << "\nDati salvati con successo in '" << filename << "'." << std::endl;
}

void CRM::carica_da_file(const std::string& filename){

    std::ifstream file(filename);

    if (!file.is_open()){

        std::cout << "\nNessun salvataggio trovato. Avvio con database vuoto." << std::endl;
        return;
    }

    lista_clienti.clear();
    std::string riga;
    Cliente* cliente_corrente = nullptr;
    int max_id = 0;

    while (std::getline(file, riga)){

        if (trim(riga).empty()) continue;
        
        //ss per analizzare la riga estraendo token separati da '|'
        std::stringstream ss(riga);
        std::string tag;
        std::getline(ss, tag, '|');

        try{
            if (tag == "CLIENTE") {

                std::string id_str, nome, cognome, tel;
                std::getline(ss, id_str, '|');
                std::getline(ss, nome, '|');
                std::getline(ss, cognome, '|');
                std::getline(ss, tel, '|');

                int id = std::stoi(id_str);
                if (id > max_id) max_id = id;

                lista_clienti.emplace_back(id, nome, cognome, tel);
                cliente_corrente = &lista_clienti.back();
                
            }
            else if (tag == "INTERAZIONE" && cliente_corrente != nullptr){

                std::string tipo, data, desc;
                std::getline(ss, tipo, '|');
                std::getline(ss, data, '|');
                std::getline(ss, desc, '|');
                
                cliente_corrente->aggiungi_interazione(Interazione(tipo, data, desc));
            }
            else if (tag =="FINE_CLIENTE"){
                cliente_corrente = nullptr;
            }

        } catch (const std::exception&){
            cliente_corrente = nullptr;
        } 
    }

    //per mantenere l'ordine degli ID anche dopo il caricamento da file
    prossimo_id = max_id + 1;
    file.close();
    std::cout << "\nDati caricati da '" << filename << "'." << std::endl;
    
}
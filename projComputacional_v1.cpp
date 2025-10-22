#include<iostream>
#include<string>
#include<list>
#include<fstream>

using namespace std;

class Consulta{
    // inserir um numero de protocolo pra consulta 
    //para ser usado na pesquisa de uma consulta
    private:
        int protocolo;
        string nome;
        string especialidade;
        string data;
        string hora;
    public:
        // construtor
        Consulta(){}

    // metodos GET
    int getProtocolo(){
        return this->protocolo;
    }
    string getNome(){
        return this->nome;
    }
    string getEspecialidade(){
        return this->especialidade;
    }
    string getData(){
        return this->data;
    }
    string getHora(){
        return this->hora;
    }
    // metodos SET
    void setProtocolo(int p){
        protocolo = p;
    }
    void setNome(string n){
        nome = n;
    }
    void setEspecialidade(string e){
        especialidade = e;
    }
    void setData(string d){
        data = d;
    }
    void setHora(string h){
        hora = h;
    }
};

// AGENDA
class Agenda{
    private:
        list<Consulta> agenda;
        string nomeArquivo = "agenda.txt";
    public:
        // construtor
        Agenda(){};

        int gerarNrProtocolo(){
        /**
         * Consulta o ultimo protocolo registrado e cria o proximo
         * Se nao existir ultimo protocolo, inicia a numeracao
         */
            int protocolo = 0;
            string linha;
            ifstream arquivo(nomeArquivo);

            // verifica se o arquivo existe
            if (arquivo.good()){
                // se existir le arquivo ate encontrar o numero do ultimo protocolo registrado
                if(arquivo.is_open()){
                    while(getline(arquivo, linha)){
                        // verifica se existe protocolo na linha
                    size_t pos = linha.find("protocolo");
                    if (pos != string::npos) { // se a palavra nao for encontrada pos recebe o valor de npos
                        protocolo = stoi(linha.substr(pos+11));
                        //break; // para o loop while
                    } 
                    arquivo.close();
                    }
                    if (protocolo==0)
                        cout << "Nenhum protocolo encontrado..." << endl;
                } else {
                        cout << "Erro ao abrir o arquivo..." << endl;    
                }
            }
            return protocolo;
        }
        
        // AGENDAR NOVA CONSULTA
        void agendarConsulta() {
            Consulta nova;
            char c;
            int p;
            string n, e, d, h;

            // loop na hora de registrar, caso o usuario insira algum dado errado
            do{
                do{
                    cin.ignore();
                    cout << "\n--- AGENDAR CONSULTA ---\n";
                    p = gerarNrProtocolo() + 1;
                    cout << "Protocolo: " << p << endl;
                    nova.setProtocolo(p);
                    cout << "Nome do paciente: ";
                    getline(cin, n);
                    nova.setNome(n);
                    cout << "Especialidade: ";
                    getline(cin, e);
                    nova.setEspecialidade(e);
                    cout << "Data (DD/MM/AAAA): ";
                    getline(cin, d);
                    nova.setData(d);
                    cout << "Hora (HH:MM): ";
                    getline(cin, h);
                    nova.setHora(h);
                    cout << "Deseja salvar esta nova consulta [s/n]? ";
                    cin >> c;
                    imprimirConsulta(nova);
                    cout << "\n✅ Consulta agendada com sucesso!\n";
                } while (c=='n'||c=='N');
                cout << "Deseja agendar outra consulta [s/n]?";
                cin >> c;
            } while (c=='s'||c=='S');

            agenda.push_back(nova);
            salvarConsulta(nova);
        }
        
        void imprimirConsulta(Consulta c){
            cout << "CONSULTA AGENDADA" << endl;
            cout << "-----------------------------------------" << endl;
            cout << "Protocolo: " << c.getProtocolo() << endl;
            cout << "Nome: " << c.getNome() << endl;
            cout << "Especialidade: " << c.getEspecialidade() << endl;
            cout << "Data: " << c.getData() << endl;
            cout << "Hora: " << c.getHora() << endl;
            cout << "-----------------------------------------" << endl;
        }

        void salvarConsulta(Consulta c){
            ifstream arquivo;
            //cout << "Situacao do arquivo: " << arquivo.good() << endl;
            if (!arquivo.good()){
                // se existe abre o arquivo para escrever
                ofstream arquivo(nomeArquivo, ios::app);
                if(arquivo.is_open()){
                arquivo << endl;
                arquivo << "protocolo: " << c.getProtocolo() << endl;
                arquivo << "----------------------------------------" << endl;
                arquivo << "nome: " << c.getNome() << endl;
                arquivo << "especialidade: " << c.getEspecialidade() << endl;
                arquivo << "data: " << c.getData() << endl;
                arquivo << "hora: " << c.getHora() << endl;
                arquivo << "----------------------------------------" << endl;
                arquivo.close();
                } else {
                        cout << "Erro ao abrir o arquivo..." << endl;
                }
            } else {
                // se nao existir cria o arquivo
                ofstream arquivo(nomeArquivo);
                if(arquivo.is_open()){
                arquivo << "REGISTRO DE CONSULTAS___________________" << endl;
                arquivo << "protocolo: " << c.getProtocolo() << endl;
                arquivo << "----------------------------------------" << endl;
                arquivo << "nome: " << c.getNome() << endl;
                arquivo << "especialidade: " << c.getEspecialidade() << endl;
                arquivo << "data: " << c.getData() << endl;
                arquivo << "hora: " << c.getHora() << endl;
                arquivo << "----------------------------------------" << endl;
                arquivo.close();
                } else {
                        cout << "Erro ao abrir o arquivo..." << endl;
                }
            }
        }
};

class Menu{
    public:
     int opcao;
     char c;
     
     // construtor
     Menu(){};

    void menuHome(){
        Agenda a;

        do{
            cout << "O que vc precisa fazer?" << endl;
            cout << "1. Registrar consulta" << endl;
            cout << "2. Reagendar consulta" << endl;
            cout << "0. Sair" << endl;
            cin >> opcao;

            switch (opcao){
                case 1: // registrar consulta
                    a.agendarConsulta();
                    opcao = -1;
                    break;
                case 2: // reagendar consulta
                    break;
                case 0: // sair
                    break;
            }
        } while (opcao < 0 || opcao > 2);
    }
};

int main(){

    Menu m;
    m.menuHome();
    return 0;
}
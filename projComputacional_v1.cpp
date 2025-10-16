#include<iostream>
#include<string>
#include<list>

using namespace std;

class Consulta{
    
};
class Agenda{
    private:
        list<Consulta> agenda;
    public:
        // construtor
        Agenda(){};

        void incluiConsulta(){

        }

};

class Menu{
    public:
     int opcao;
     string continuar;
     
     // construtor
     Menu(){};

    void menuHome(){
        do{
            cout << "O que vc precisa fazer?" << endl;
            cout << "1. Registrar consulta" << endl;
            cout << "2. Reagendar consulta" << endl;
            cout << "0. Sair" << endl;
            cin >> opcao;
        // } while(continuar == 's' || continuar 'S')
        } while (opcao < 0 || opcao > 2);

        switch (opcao){
            case 1: // registrar consulta
                break;
            case 2: // reagendar consulta
                break;
            case 0: // sair
                break;
        }
    }

    void menuRegistra(){


    }
    


};


int main(){

    return 0;
}
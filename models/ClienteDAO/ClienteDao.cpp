#include <stdexcept>
#include <nlohmann/json.hpp>
#include <vector>
#include <fstream>
#include "ClienteDAO.hpp"

using json = nlohmann::json;

using namespace std;

void ClienteDAO::Abrir(){

    ifstream arquivo("clientes.json");
    
    if(!arquivo.is_open()){
        objetos.clear();
        return;
    }

    json dados;

    arquivo >> dados;
    arquivo.close();

    objetos.clear();

    for(const auto& item: dados){
        objetos.push_back(Cliente::from_json(item));
    }
}

void ClienteDAO::Salvar(){

    json dados = json::array();

    for(const Cliente& c : objetos){
        dados.push_back(c.to_json());
    }

    ofstream arquivo("clientes.json");

    if(!arquivo.is_open()){
        throw runtime_error("Não foi possivel abrir o arquivo!");
    }

    arquivo << dados.dump(4);
    arquivo.close();
}
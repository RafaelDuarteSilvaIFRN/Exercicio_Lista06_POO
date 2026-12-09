#include <stdexcept>
#include <nlohmann/json.hpp>
#include <vector>
#include <fstream>
#include "VendaDAO.hpp"

using namespace std;
using json = nlohmann::json;

void VendaDAO::Abrir(){
    ifstream arquivo("venda.json");

    if(!arquivo.is_open()){
        objetos.clear();
        return;
}

json dados;
arquivo >> dados;
arquivo.close();

objetos.clear();

for(const auto& item: dados){
    objetos.push_back(Venda::from_json(item));
} 
}

void VendaDAO::Salvar(){
json dados = json::array();

for(const Venda& c: objetos){
  dados.push_back(c.to_json());
}

ofstream arquivo("venda.json");

if(!arquivo.is_open()){
    throw runtime_error("Não foi possivel salvar o arquivo");
}

arquivo << dados.dump(4);
arquivo.close();
}

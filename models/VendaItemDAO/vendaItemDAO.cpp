#include <stdexcept>
#include <nlohmann/json.hpp>
#include <vector>
#include <fstream>
#include "vendaItemDAO.hpp"

using namespace std;
using json = nlohmann::json;

void VendaItemDAO::Abrir(){
    ifstream arquivo("vendaItem.json");

    if(!arquivo.is_open()){
        objetos.clear();
        return;
}

json dados;
arquivo >> dados;
arquivo.close();

objetos.clear();

for(const auto& item: dados){
    objetos.push_back(VendaItem::from_json(item));
} 
}

void VendaItemDAO::Salvar(){
json dados = json::array();

for(const VendaItem& c: objetos){
  dados.push_back(c.to_json());
}

ofstream arquivo("vendaItem.json");

if(!arquivo.is_open()){
    throw runtime_error("Não foi possivel salvar o arquivo");
}

arquivo << dados.dump(4);
arquivo.close();
}

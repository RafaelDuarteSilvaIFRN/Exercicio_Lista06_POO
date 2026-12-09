#include <stdexcept>
#include <nlohmann/json.hpp>
#include <vector>
#include <fstream>
#include "CategoriaDAO.hpp"

using namespace std;
using json = nlohmann::json;

void CategoriaDAO::Abrir(){
    ifstream arquivo("categoria.json");

    if(!arquivo.is_open()){
        objetos.clear();
        return;
}

json dados;
arquivo >> dados;
arquivo.close();

objetos.clear();

for(const auto& item: dados){
    objetos.push_back(Categoria::from_json(item));
} 
}

void CategoriaDAO::Salvar(){
json dados = json::array();

for(const Categoria& c: objetos){
  dados.push_back(c.to_json());
}

ofstream arquivo("categoria.json");

if(!arquivo.is_open()){
    throw runtime_error("Não foi possivel salvar o arquivo");
}

arquivo << dados.dump(4);
}

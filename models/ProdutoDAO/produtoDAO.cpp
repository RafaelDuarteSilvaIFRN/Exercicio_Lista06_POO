#include <stdexcept>
#include <nlohmann/json.hpp>
#include <vector>
#include <fstream>
#include "produtoDAO.hpp"

using json = nlohmann::json;
using namespace std;

void ProdutoDAO::Abrir(){
    ifstream arquivo("produto.json");

    if(!arquivo.is_open()){
        objetos.clear();
        return;
}

json dados;
arquivo >> dados;
arquivo.close();

objetos.clear();

for(const auto& item: dados){
    objetos.push_back(Produto::from_json(item));
} 
}

void ProdutoDAO::Salvar(){
json dados = json::array();

for(const Produto& c: objetos){
  dados.push_back(c.to_json());
}

ofstream arquivo("produto.json");

if(!arquivo.is_open()){
    throw runtime_error("Não foi possivel salvar o arquivo");
}

arquivo << dados.dump(4);
arquivo.close();
}

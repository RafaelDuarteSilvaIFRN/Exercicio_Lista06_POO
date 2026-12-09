#include <stdexcept>
#include "Cliente.hpp"

Cliente::Cliente(int id, string n, string e, string f, string s, string funcao){
    setId(id);
    setNome(n);
    setEmail(e);
    setFone(f);
    setSenha(s);
    setFuncao(funcao);
}

void Cliente::setId(int id){
        if(id > 0){
          this -> id = id;
        } else{
           throw invalid_argument("Id invalido!");  
        }
}

int Cliente::getId() const{
    return id;
}

void Cliente::setNome(string nome){
    if(!nome.empty()){
        this -> nome = nome;
    } else{
        throw invalid_argument("Nome vazio!");  
    }
}

string Cliente::getNome() const{
    return nome;
}

void Cliente::setEmail(string email){
    if(!email.empty()){
        this -> email = email;
    } else{
        throw invalid_argument("Email vazio!");  
    }
}

string Cliente::getEmail() const{
    return email;
}

void Cliente::setFone(string fone){
    if(!fone.empty()){
        this -> fone = fone;
    } else{
        throw invalid_argument("Fone vazio!");  
    }
}

string Cliente::getFone() const{
    return fone;
}

void Cliente::setSenha(string senha){

    if(!senha.empty()){

        this -> senha = senha;

    } else {
        throw invalid_argument("Senha vazia!");
    }

}

string Cliente::getSenha() const{
    return senha;
}

void Cliente::setFuncao(string funcao){

    if(funcao != "admin" && funcao != "entregador" && funcao != "cliente"){
        throw invalid_argument("Função invalida!");
    }

    this -> funcao = funcao;
}

string Cliente::getFuncao() const{
    return funcao;
}

string Cliente::ToString() const{

    return "Id: " + to_string(id) + "\nNome: " + nome +
            "\nEmail: " + email + "\nFone: " + fone + "\nFunção: " + funcao;

}

json Cliente::to_json() const {

    json dados;

    dados["id"] = id;
    dados["nome"] = nome;
    dados["email"] = email;
    dados["fone"] = fone;
    dados["senha"] = senha;
    dados["funcao"] = funcao;

    return dados;
}

Cliente Cliente::from_json(json dic){

    int id = dic.at("id").get<int>();
    string nome = dic.at("nome").get<string>();
    string email = dic.at("email").get<string>();
    string fone = dic.at("fone").get<string>();
    string senha = dic.at("senha").get<string>();
    string funcao = dic.at("funcao").get<string>();
    
    
    return Cliente(id, nome, email, fone, senha, funcao);
    
}
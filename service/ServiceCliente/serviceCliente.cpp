#include "serviceCliente.hpp"
#include <stdexcept>

ClienteDAO ServiceCliente::clienteDAO;


void ServiceCliente::cliente_admin(){

    for(const Cliente& c: ServiceCliente::cliente_listar()){

            if(c.getFuncao() == "admin"){
                return;
            }
    }

    int id = cliente_id();

    Cliente admin(id, "admin", "admin", "0", "admin", "admin");
    clienteDAO.Inserir(admin);
}

void ServiceCliente::cliente_inserir(int id, const string& nome, const string& email, const string& fone, const string& senha, const string& funcao) {
    
    if (nome.empty()) {
        throw invalid_argument("Nome do cliente vazio!");
    }

    if (email.empty()) {
        throw invalid_argument("Email do cliente vazio!");
    }

    if (fone.empty()) {
        throw invalid_argument("Fone do cliente vazio!");
    }

    if (senha.empty()) {
        throw invalid_argument("Senha do cliente vazio!");
    }

    clienteDAO.Abrir();

   for(const Cliente& c : clienteDAO.Listar()){

        if(c.getEmail() == email){
            throw invalid_argument("Email ja existe!");
        }
   }
   
    Cliente c(id, nome, email, fone, senha, funcao);
    clienteDAO.Inserir(c);
    clienteDAO.Salvar();
}

vector<Cliente> ServiceCliente::cliente_listar() {
    clienteDAO.Abrir();
    return clienteDAO.Listar();
}

Cliente ServiceCliente::cliente_listar_id(int id) {
    clienteDAO.Abrir();
    return clienteDAO.Listar_Id(id);
}

Cliente ServiceCliente::cliente_login(const string& email, const string& senha){

    if(email.empty()){
       throw invalid_argument("Email vazio!");
    } else if(senha.empty()){
       throw invalid_argument("Senha vazia!"); 
    }

    for(const Cliente& c: ServiceCliente::cliente_listar()){

        if(c.getEmail() == email){
            
            if(c.getSenha() == senha){
                return c;
            }
                throw invalid_argument("Senha incorreta!");
        }
           
    }
        throw invalid_argument("Cliente não encontrado!");
}

int ServiceCliente::cliente_id(){

    int maiorId = 0;

    for(const Cliente& c: ServiceCliente::cliente_listar()){

        if(c.getId() > maiorId){
           maiorId = c.getId(); 
        }


    }
    return maiorId + 1;
}

void ServiceCliente::cliente_atualizar(int id, const string& nome, const string& email, const string& fone) {
    if (nome.empty()) {
        throw invalid_argument("Nome do cliente vazio!");
    }

    clienteDAO.Abrir();
    Cliente c = clienteDAO.Listar_Id(id);
    c.setNome(nome);
    c.setEmail(email);
    c.setFone(fone);

    clienteDAO.Atualizar(c);
    clienteDAO.Salvar();
}

void ServiceCliente::cliente_excluir(int id) {
    clienteDAO.Abrir();
    Cliente c = clienteDAO.Listar_Id(id);
    clienteDAO.Excluir(c.getId());
    clienteDAO.Salvar();
}


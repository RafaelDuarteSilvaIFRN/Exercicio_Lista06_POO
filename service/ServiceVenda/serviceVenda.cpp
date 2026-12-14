#include "serviceVenda.hpp"
#include "../../models/Venda/Venda.hpp"
#include <stdexcept>

VendaDAO ServiceVenda::vendadao;
ClienteDAO ServiceVenda::clienteDAO;

void ServiceVenda::venda_inserir(int id, int id_cliente) {
    if (id_cliente <= 0) {
        throw invalid_argument("id de cliente não encontrado!");
    }

    clienteDAO.Abrir();
    clienteDAO.Listar_Id(id_cliente);

    vendadao.Abrir();
    Venda v(id);
    v.setIdCliente(id_cliente);
    vendadao.Inserir(v);
    vendadao.Salvar();
}

vector<Venda> ServiceVenda::venda_Listar() {
    vendadao.Abrir();
    return vendadao.Listar();
}

Venda ServiceVenda::venda_listar_id(int id) {
    vendadao.Abrir();
    return vendadao.Listar_Id(id);
}

void ServiceVenda::venda_atualizar(int id, int id_cliente, double total) {
    if (id_cliente <= 0) {
        throw invalid_argument("Nome de cliente vazio!\n");
    }

    vendadao.Abrir();
    Venda v = vendadao.Listar_Id(id);
    v.setIdCliente(id_cliente);
    v.setTotal(total);

    vendadao.Atualizar(v);
    vendadao.Salvar();
}

void ServiceVenda::venda_excluir(int id) {
    vendadao.Abrir();
    Venda v = vendadao.Listar_Id(id);
    vendadao.Excluir(v.getId());
    vendadao.Salvar();
}

int ServiceVenda::venda_carrinho(int id_cliente){

    for(const Venda& v: venda_Listar()){
        if(id_cliente == v.getIdCliente() && v.getCarrinho()){
           return v.getId(); 
        }
    }

    return 0;
}

int ServiceVenda::venda_id(){

    int PercorrerIdVenda = 0;

    for(const Venda& v: ServiceVenda::venda_Listar()){

        if(v.getId() > PercorrerIdVenda){
           PercorrerIdVenda = v.getId(); 
        }


    }
    return PercorrerIdVenda + 1;
}

int ServiceVenda::venda_CriarCarrinho(int id_cliente){

    if (id_cliente <= 0) {
        throw invalid_argument("id de cliente não encontrado!");
    }

    clienteDAO.Listar_Id(id_cliente);
    
    int idCarrinho = venda_carrinho(id_cliente);
    
    if(idCarrinho > 0){

        return idCarrinho;
        
    }
    
    Venda v(venda_id());

    v.setIdCliente(id_cliente);
    v.setCarrinho(true);


    vendadao.Abrir();

    vendadao.Inserir(v);
    vendadao.Salvar();

    return v.getId();
}
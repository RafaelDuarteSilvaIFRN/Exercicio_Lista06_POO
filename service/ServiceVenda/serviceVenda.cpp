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

void ServiceVenda::venda_finalizar(int id_cliente){

    int carrinhoId = venda_carrinho(id_cliente);
    if(carrinhoId <= 0){
        throw invalid_argument("Nenhum carrinho encontrado!");
    }

    bool itensCheck = false;

    for(const VendaItem& item: ServiceVendaItem::vendaItem_listar()){

        if(item.getIdVenda() == carrinhoId){
            itensCheck = true;

            Produto produto = ServiceProduto::produto_listar_id(item.getIdProduto());

            if(item.getQuantidade() > produto.getEstoque()){
               throw invalid_argument("Estoque insuficiente!"); 
            }

        }


    }

    if(itensCheck == false){
       throw invalid_argument("Carrinho vazio!"); 
    }


    double compraTotal = 0.0;

    for(const VendaItem& item: ServiceVendaItem::vendaItem_listar()){

        if(item.getIdVenda() == carrinhoId){
            Produto produto = ServiceProduto::produto_listar_id(item.getIdProduto());
            int estoqueNovo = produto.getEstoque() - item.getQuantidade();

            ServiceProduto::produto_atualizar(
                produto.getId(), produto.getIdCategoria(), 
                estoqueNovo, produto.getDescricao(), 
                produto.getPreco(), produto.getImagem()
            );
            compraTotal += item.getPreco() * item.getQuantidade();
        }

    }


    vendadao.Abrir();
    Venda v = vendadao.Listar_Id(carrinhoId);
    v.setTotal(compraTotal);
    v.setCarrinho(false);

    vendadao.Atualizar(v);
    vendadao.Salvar();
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

void ServiceVenda::venda_distribuir(int idVenda, int idEntregador){

     if (idEntregador <= 0) {
        throw invalid_argument("Entregador invalido!");
    }

    vendadao.Abrir();

    Venda venda = vendadao.Listar_Id(idVenda);

    if (venda.getCarrinho()) {
        throw invalid_argument("Compra não finalizada!");
    }

    if (venda.getIdEntregador() != 0) {
        throw invalid_argument("Compra ja foi atribuida");
    }

    if (venda.getEntregue()) {
        throw invalid_argument("compra ja foi entregue!");
    }

    clienteDAO.Abrir();

    Cliente entregador = clienteDAO.Listar_Id(idEntregador);

    if (entregador.getFuncao() != "entregador") {
        throw invalid_argument("Usuario selecionado nao e um entregador!");
    }

    venda.setIdEntregador(idEntregador);

    vendadao.Atualizar(venda);
    vendadao.Salvar();
}

void ServiceVenda::venda_confirmarEntrega(int idVenda, int idEntregador){

    vendadao.Abrir();

    Venda venda = vendadao.Listar_Id(idVenda);

    if(venda.getIdEntregador() != idEntregador){
       throw invalid_argument("Essa entrega não pertence a você"); 
    }

    if(venda.getEntregue()){
       throw invalid_argument("Entrega ja foi confirmado!"); 
    }

    venda.setEntregue(true);

    vendadao.Atualizar(venda);
    vendadao.Salvar();
}
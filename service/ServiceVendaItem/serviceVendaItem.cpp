#include "serviceVendaItem.hpp"
#include "../../models/VendaItem/vendaItem.hpp"
#include "../ServiceProduto/serviceProduto.hpp"
#include <stdexcept>

VendaItemDAO ServiceVendaItem::vendaItemDAO;
ProdutoDAO ServiceVendaItem::produtoDAO;
VendaDAO ServiceVendaItem::vendaDAO;

void ServiceVendaItem::vendaItem_inserir(int id, int id_venda, int id_produto, int qtd) {
    if (id_venda <= 0) {
        throw invalid_argument("Venda não encontrada!");
    }

    if (id_produto <= 0) {
        throw invalid_argument("Produto não encontrado!");
    }

    vendaDAO.Abrir();
    vendaDAO.Listar_Id(id_venda);
   
    produtoDAO.Abrir();
    Produto p = produtoDAO.Listar_Id(id_produto);

    if(qtd > p.getEstoque()){
       throw invalid_argument("Estoque insuficiente!"); 
    }

    vendaItemDAO.Abrir();
    VendaItem v(id, qtd, p.getPreco());
    
    v.setIdVenda(id_venda);
    v.setIdProduto(id_produto);

    vendaItemDAO.Inserir(v);
    vendaItemDAO.Salvar();
}

void ServiceVendaItem::vendaItem_adicionarUnidade(int id_venda, int id_produto){

    for(const VendaItem& item: vendaItem_listar()){

        if(item.getIdVenda() == id_venda && item.getIdProduto() == id_produto){
            int qtdAtual = item.getQuantidade();

            ServiceVendaItem::vendaItem_atualizar(item.getId(), id_venda, id_produto, qtdAtual  + 1);
            return;
        }

    }
    int id = vendaItem_id();
    ServiceVendaItem::vendaItem_inserir(id, id_venda, id_produto, 1);
}

vector<VendaItem> ServiceVendaItem::vendaItem_listar() {
    vendaItemDAO.Abrir();
    return vendaItemDAO.Listar();
}

int ServiceVendaItem::vendaItem_id(){

    int idVendaItem = 0;

    for(const VendaItem& v: ServiceVendaItem::vendaItem_listar()){

        if(v.getId() > idVendaItem){
           idVendaItem = v.getId(); 
        }


    }
    return idVendaItem + 1;
}

VendaItem ServiceVendaItem::vendaItem_listar_id(int id) {
    vendaItemDAO.Abrir();
    return vendaItemDAO.Listar_Id(id);
}

void ServiceVendaItem::vendaItem_atualizar(int id, int id_venda, int id_produto, int qtd) {
    
    if (id_venda <= 0) {
        throw invalid_argument("Venda vazia!\n");
    }
    
    if (id_produto <= 0) {
        throw invalid_argument("Produto vazio!\n");
    }

    vendaItemDAO.Abrir();
    VendaItem v = vendaItemDAO.Listar_Id(id);
    v.setIdProduto(id_produto);
    v.setIdVenda(id_venda);
    v.setQuantidade(qtd);

    Produto p = ServiceProduto::produto_listar_id(id_produto);

    if(qtd > p.getEstoque()){
       throw invalid_argument("Estoque insuficiente!\n"); 
    }

    vendaItemDAO.Atualizar(v);
    vendaItemDAO.Salvar();
}

void ServiceVendaItem::vendaItem_excluir(int id) {
    vendaItemDAO.Abrir();
    VendaItem v = vendaItemDAO.Listar_Id(id);
    vendaItemDAO.Excluir(v.getId());
    vendaItemDAO.Salvar();
}
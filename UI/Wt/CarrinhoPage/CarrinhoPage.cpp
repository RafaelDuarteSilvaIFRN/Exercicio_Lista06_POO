
#include "CarrinhoPage.hpp"

#include <Wt/WText.h>
#include <Wt/WLineEdit.h>
#include <Wt/WPushButton.h>
#include <Wt/WLabel.h>
#include <Wt/WBreak.h>
#include <Wt/WTable.h>

#include "../../../service/ServiceVendaItem/serviceVendaItem.hpp"
#include "../../../service/ServiceVenda/serviceVenda.hpp"
#include "../../../service/ServiceProduto/serviceProduto.hpp"
#include "../../../service/ServiceCategoria/serviceCategoria.hpp"

#include <string>
#include <stdexcept>
#include <memory>

using namespace std;

CarrinhoPage::CarrinhoPage(int id) {

    idCliente = id;
    areaTabela = nullptr;

    addWidget(make_unique<Wt::WText>(
        "<h2>Carrinho de compras</h2>"
    ));

    addWidget(make_unique<Wt::WBreak>());

    areaTabela = addWidget(make_unique<Wt::WContainerWidget>());

    auto mensagem = addWidget(make_unique<Wt::WText>(""));

    auto botaoComprar = addWidget(
       make_unique<Wt::WPushButton>("Finalizar compra") 
    );

    botaoComprar -> clicked().connect([this, mensagem](){
        try{
            ServiceVenda::venda_finalizar(idCliente);
            mensagem -> setText("Compra realizada com sucesso!");
            atualizarTabela();
        } catch(const exception& e){
            mensagem -> setText(
                string("Erro ao finalizar compra: ") + e.what()
            );
        }
    });

    atualizarTabela();
}
   
void CarrinhoPage::atualizarTabela() {

    areaTabela->clear();

    int carrinhoId = ServiceVenda::venda_carrinho(idCliente);
    if(carrinhoId <= 0){
      areaTabela -> addWidget(make_unique<Wt::WText>("Carrinho Vazio!")); 
       return;
    }

    auto tabela = areaTabela->addWidget(
        make_unique<Wt::WTable>()
    );

    tabela->setStyleClass("minhaTabela");
    tabela->setWidth(Wt::WLength("40%"));

    tabela->elementAt(0, 0)->addWidget(
        make_unique<Wt::WText>("Descrição")
    );

    tabela->elementAt(0, 1)->addWidget(
        make_unique<Wt::WText>("Quantidade")
    );

    tabela->elementAt(0, 2)->addWidget(
        make_unique<Wt::WText>("Preço unitario")
    );

    tabela -> elementAt(0, 3) -> addWidget(
        make_unique<Wt::WText>("subtotal")
    );

    tabela -> elementAt(0, 4) -> addWidget(
        make_unique<Wt::WText>("Ação")
    );

    int linha = 1;
    double TotalCompras = 0.0;

    for (const VendaItem& item : ServiceVendaItem::vendaItem_listar()) {
    
        if(item.getIdVenda() == carrinhoId){
            int idProduto = item.getIdProduto();
            Produto produto = ServiceProduto::produto_listar_id(idProduto);
            
            tabela -> elementAt(linha, 0) -> addWidget(
            make_unique<Wt::WText>(produto.getDescricao()));

            tabela -> elementAt(linha, 1) -> addWidget(
            make_unique<Wt::WText>(to_string(item.getQuantidade())));
            
            stringstream preco;
            preco << fixed << setprecision(2) << item.getPreco();  

            tabela -> elementAt(linha, 2) -> addWidget(
            make_unique<Wt::WText>("R$ " + preco.str()));
            
            double subTotalValor = item.getPreco() * item.getQuantidade();

            stringstream subTotal;
            subTotal << fixed << setprecision(2) << subTotalValor;  

            tabela -> elementAt(linha, 3) -> addWidget(
            make_unique<Wt::WText>(subTotal.str()));

            auto botaoExcluir = tabela -> elementAt(linha, 4) -> addWidget(
            make_unique<Wt::WPushButton>("Excluir"));
            
            int itemId = item.getId();

            botaoExcluir -> clicked().connect([this,itemId](){
                ServiceVendaItem::vendaItem_excluir(itemId);
                atualizarTabela();
            });

            linha++;
            TotalCompras += subTotalValor;
        }
    }

    stringstream total;
    total << fixed << setprecision(2) << TotalCompras;  

    tabela -> elementAt(linha, 2) -> addWidget(
        make_unique<Wt::WText>("Total")
    );

    tabela -> elementAt(linha, 3) -> addWidget(
        make_unique<Wt::WText>("R$ " + total.str())   
    );
}
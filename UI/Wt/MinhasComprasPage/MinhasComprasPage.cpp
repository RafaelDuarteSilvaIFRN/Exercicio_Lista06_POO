
#include "MinhasComprasPage.hpp"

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
#include <ctime>

using namespace std;

MinhasComprasPage::MinhasComprasPage(int id) {

    idCliente = id;
    areaTabela = nullptr;
    areaDetalhes = nullptr;

    addWidget(make_unique<Wt::WText>(
        "<h2>Minhas compras</h2>"
    ));

    addWidget(make_unique<Wt::WBreak>());

    areaTabela = addWidget(make_unique<Wt::WContainerWidget>());
    areaDetalhes = addWidget(make_unique<Wt::WContainerWidget>());

    auto mensagem = addWidget(make_unique<Wt::WText>(""));

    atualizarTabela();
}
   
void MinhasComprasPage::atualizarTabela() {

    areaTabela->clear();

    auto tabela = areaTabela->addWidget(
        make_unique<Wt::WTable>()
    );

    tabela->setStyleClass("minhaTabela");
    tabela->setWidth(Wt::WLength("40%"));

    tabela->elementAt(0, 0)->addWidget(
        make_unique<Wt::WText>("Data")
    );

    tabela->elementAt(0, 1)->addWidget(
        make_unique<Wt::WText>("Produto")
    );

    tabela->elementAt(0, 2)->addWidget(
        make_unique<Wt::WText>("Total")
    );

    tabela -> elementAt(0, 3) -> addWidget(
        make_unique<Wt::WText>("Status")
    );

    tabela -> elementAt(0, 4) -> addWidget(
        make_unique<Wt::WText>("Ação")
    );

    int linha = 1;

    
    for (const Venda& venda: ServiceVenda::venda_Listar()) {
    
        if(venda.getIdCliente() == idCliente && !venda.getCarrinho()){

            time_t tempo = chrono::system_clock::to_time_t(venda.getData());

            tm dataLocal{};
            localtime_r(&tempo, &dataLocal);

            ostringstream dataString;

            dataString << put_time(&dataLocal, "%d/%m/%Y");

            tabela -> elementAt(linha, 0) -> addWidget(
            make_unique<Wt::WText>(dataString.str()));
           

            for(const VendaItem& item: ServiceVendaItem::vendaItem_listar()){

               if(item.getIdVenda() == venda.getId()){
                    
                    Produto produto = ServiceProduto::produto_listar_id(item.getIdProduto());
                    auto ProdutoTabela = tabela -> elementAt(linha, 1);

                    ProdutoTabela -> addWidget(make_unique<Wt::WText>(produto.getDescricao()));

                    ProdutoTabela -> addWidget(make_unique<Wt::WBreak>());

               } 

            }    

            stringstream total;
            total << fixed << setprecision(2) << venda.getTotal();      

            tabela -> elementAt(linha, 2) -> addWidget(
            make_unique<Wt::WText>("R$ " + total.str()));


            string status;
            
            if(venda.getEntregue()){
                status = "Entregue";
            } else if(venda.getIdEntregador() > 0){
               status = "Entregador atribuido"; 
            } else{
                status = "Aguardando distribuição";
            }

            tabela -> elementAt(linha, 3) -> addWidget(
            make_unique<Wt::WText>(status));
            
            auto botaoDetalhes = tabela -> elementAt(linha, 4) -> addWidget(
            make_unique<Wt::WPushButton>("Detalhes da compra"));
            
            int idVenda = venda.getId();    

            botaoDetalhes -> clicked().connect([this, idVenda](){
                mostrarDetalhes(idVenda);
            });
            linha++;    
            addWidget(make_unique<Wt::WBreak>());
            addWidget(make_unique<Wt::WBreak>());
        } 
        
    }
}

void MinhasComprasPage::mostrarDetalhes(int idVenda){

    areaDetalhes -> clear();

    areaDetalhes -> addWidget(
        make_unique<Wt::WText>("<h3>Detalhes da compra</h3>")
    );

    auto tabela = areaDetalhes -> addWidget(
    make_unique<Wt::WTable>());

    tabela->elementAt(0, 0)->addWidget(
    make_unique<Wt::WText>("Produto")
    );

    tabela->elementAt(0, 1)->addWidget(
        make_unique<Wt::WText>("Quantidade")
    );

    tabela->elementAt(0, 2)->addWidget(
        make_unique<Wt::WText>("Preço unitário")
    );

    tabela->elementAt(0, 3)->addWidget(
        make_unique<Wt::WText>("Subtotal")
    );    

    int linha = 1;

    for(const VendaItem& item: ServiceVendaItem::vendaItem_listar()){

        if(item.getIdVenda() == idVenda){

            Produto produto = ServiceProduto::produto_listar_id(item.getIdProduto());
            
            tabela->elementAt(linha, 0)->addWidget(
            make_unique<Wt::WText>(produto.getDescricao()));
            
            tabela->elementAt(linha, 1)->addWidget(
            make_unique<Wt::WText>(to_string(item.getQuantidade())));

            stringstream precoUnit;
            precoUnit << fixed << setprecision(2) << item.getPreco();      

            tabela->elementAt(linha, 2)->addWidget(
            make_unique<Wt::WText>("R$ " + precoUnit.str()));

            double subTotalValor = item.getPreco() * item.getQuantidade();

            stringstream subTotal;
            subTotal << fixed << setprecision(2) << subTotalValor; 

            tabela->elementAt(linha, 3)->addWidget(
            make_unique<Wt::WText>("R$ " + subTotal.str()));

            linha++;
        }

    }
}
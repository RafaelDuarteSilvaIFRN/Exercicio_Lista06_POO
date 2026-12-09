
#include "VendaItemPage.hpp"

#include <Wt/WText.h>
#include <Wt/WLineEdit.h>
#include <Wt/WPushButton.h>
#include <Wt/WLabel.h>
#include <Wt/WBreak.h>
#include <Wt/WComboBox.h>
#include <Wt/WTable.h>

#include <ctime>
#include <iomanip>
#include <sstream>

#include "../../../service/ServiceVendaItem/serviceVendaItem.hpp"
#include "../../../service/ServiceVenda/serviceVenda.hpp"
#include "../../../service/ServiceProduto/serviceProduto.hpp"

#include <string>
#include <vector>
#include <stdexcept>
#include <memory>

using namespace std;

VendaItemPage::VendaItemPage() {

    addWidget(make_unique<Wt::WText>(
        "<h2>Gerenciamento de itens de vendas</h2>"
    ));

    addWidget(make_unique<Wt::WBreak>());

    addWidget(make_unique<Wt::WLabel>("ID:"));
    auto campoId = addWidget(make_unique<Wt::WLineEdit>());
    
    addWidget(make_unique<Wt::WBreak>());
    addWidget(make_unique<Wt::WBreak>());
    
    addWidget(make_unique<Wt::WLabel>("Venda:"));
    auto campoVenda = addWidget(make_unique<Wt::WComboBox>());
    
    addWidget(make_unique<Wt::WBreak>());
    addWidget(make_unique<Wt::WBreak>());

    addWidget(make_unique<Wt::WLabel>("Produto:"));
    auto campoProduto = addWidget(make_unique<Wt::WComboBox>());
    
    addWidget(make_unique<Wt::WBreak>());
    addWidget(make_unique<Wt::WBreak>());
    
    addWidget(make_unique<Wt::WLabel>("Quantidade:"));
    auto campoQuantidade = addWidget(make_unique<Wt::WLineEdit>());
    
    addWidget(make_unique<Wt::WBreak>());
    addWidget(make_unique<Wt::WBreak>());
    
   /* addWidget(make_unique<Wt::WLabel>("Preço unitario:"));
    auto campoPrecoUnit = addWidget(make_unique<Wt::WLineEdit>()); */
    
    
    addWidget(make_unique<Wt::WBreak>());
    addWidget(make_unique<Wt::WBreak>());

   vector<Venda> vendas = ServiceVenda::venda_Listar();
   vector<int> idVenda;
    
    for(const Venda& vendaItem: vendas){

        campoVenda -> addItem("Venda " + to_string(vendaItem.getId()));
        idVenda.push_back(vendaItem.getId());
    }

    vector<Produto> produtos = ServiceProduto::produto_listar();
    vector<int> idProduto;
    
    for(const Produto& produto: produtos){

        campoProduto -> addItem(produto.getDescricao());
        idProduto.push_back(produto.getId());
    }

    auto botaoCadastrar = addWidget(
        make_unique<Wt::WPushButton>("Cadastrar itens de vendaItem")
    );

    addWidget(make_unique<Wt::WBreak>());
    addWidget(make_unique<Wt::WBreak>());

    auto botaoBuscar = addWidget(
        make_unique<Wt::WPushButton>("Buscar itens de vendaItem")
    );

    addWidget(make_unique<Wt::WBreak>());
    addWidget(make_unique<Wt::WBreak>());

    auto botaoAtualizar = addWidget(
        make_unique<Wt::WPushButton>("Atualizar itens de vendaItem")
    );

    addWidget(make_unique<Wt::WBreak>());
    addWidget(make_unique<Wt::WBreak>());

    auto botaoExcluir = addWidget(
        make_unique<Wt::WPushButton>("Excluir itens de vendaItem")
    );

    addWidget(make_unique<Wt::WBreak>());
    addWidget(make_unique<Wt::WBreak>());

    auto mensagem = addWidget(make_unique<Wt::WText>(""));

    auto areaTabela = addWidget(
        make_unique<Wt::WContainerWidget>()
    );

    addWidget(make_unique<Wt::WBreak>());
    addWidget(make_unique<Wt::WBreak>());
    
    auto atualizarTabela = [areaTabela]() {

        areaTabela->clear();

        auto vendaItens = ServiceVendaItem::vendaItem_listar();

        auto vendas = ServiceVenda::venda_Listar();
        auto produtos = ServiceProduto::produto_listar();

        auto tabela = areaTabela->addWidget(
            make_unique<Wt::WTable>()
        );

        tabela->setStyleClass("minhaTabela");
        tabela->setWidth(Wt::WLength("40%"));
        
        tabela->elementAt(0, 0)->addWidget(
            make_unique<Wt::WText>("ID")
        );

        tabela->elementAt(0, 1)->addWidget(
            make_unique<Wt::WText>("Venda")
        );

        tabela->elementAt(0, 2)->addWidget(
            make_unique<Wt::WText>("Produto")
        );

        tabela->elementAt(0, 3)->addWidget(
            make_unique<Wt::WText>("Preco unitario")
        );

       tabela->elementAt(0, 4)->addWidget(
            make_unique<Wt::WText>("Quantidade")
        );

        int linha = 1;
          
        for (const auto& vendaItem : vendaItens) {

            tabela->elementAt(linha, 0)->addWidget(
                make_unique<Wt::WText>(to_string(vendaItem.getId()))
            );

            string descricaoVenda = "Venda não encontrada!";

           for(const auto& venda: vendas){

            if(venda.getId() == vendaItem.getIdVenda()){

                descricaoVenda = "Venda " + to_string(venda.getId());
                break;
                }
            }

            tabela->elementAt(linha, 1)->addWidget(
                make_unique<Wt::WText>(descricaoVenda)
            );

            string descricaoProduto = "Produto não encontrado!";

           for(const auto& produto: produtos){

            if(produto.getId() == vendaItem.getIdProduto()){

                descricaoProduto = produto.getDescricao();
                break;
                }
            }

            tabela->elementAt(linha, 2)->addWidget(
                make_unique<Wt::WText>(descricaoProduto)
            );

            stringstream preco;
            preco << fixed << setprecision(2) << vendaItem.getPreco() * vendaItem.getQuantidade();

            tabela->elementAt(linha, 3)->addWidget(
                make_unique<Wt::WText>(preco.str())
            );

            tabela->elementAt(linha, 4)->addWidget(
            make_unique<Wt::WText>(to_string(vendaItem.getQuantidade()))
);

            linha++;
        }
    };

    atualizarTabela();

    botaoCadastrar->clicked().connect([=]() {

        try {

            int id = stoi(campoId->text().toUTF8());
            int indiceVenda = campoVenda -> currentIndex();
            int indiceProduto = campoProduto -> currentIndex();
            int qtd = stoi(campoQuantidade -> text().toUTF8());

            if(qtd <= 0){
                throw invalid_argument("A quantidade deve ser maior que zero");
            }

            if (indiceVenda < 0 || indiceVenda >=
                static_cast<int>(idVenda.size())) {

                throw invalid_argument("Selecione uma venda!");
            }

            int id_venda = idVenda[indiceVenda];

           
            if (indiceProduto < 0 || indiceProduto >=
                static_cast<int>(idProduto.size())) {

                throw invalid_argument("Selecione um Produto!");
            }

            int id_produto = idProduto[indiceProduto];

            ServiceVendaItem::vendaItem_inserir(id, id_venda, id_produto, qtd);

            mensagem->setText("item de venda cadastrado com sucesso!");

           campoId ->setText("");
           campoQuantidade -> setText("");

           if(!idVenda.empty()){
               campoVenda -> setCurrentIndex(0); 
            }

            if(!idProduto.empty()){
               campoProduto -> setCurrentIndex(0); 
            }

            if(qtd > produtos[indiceProduto].getEstoque()){
               throw invalid_argument("Estoque insuficiente"); 
            }

           atualizarTabela();
        }
        catch(const exception& e) {

            mensagem->setText(
                string("Erro ao cadastrar item de venda: ") + e.what()
            );
        }
    });

    botaoBuscar->clicked().connect([=]() {

    try {
        int id = stoi(campoId->text().toUTF8());

        VendaItem item = ServiceVendaItem::vendaItem_listar_id(id);

        campoQuantidade -> setText(to_string(item.getQuantidade()));

        for(size_t i = 0; i < idVenda.size(); i++){

            if(idVenda[i] == item.getIdVenda()){
            campoVenda -> setCurrentIndex(i);
            break;
            }
        }

           for(size_t i = 0; i < idProduto.size(); i++){

            if(idProduto[i] == item.getIdProduto()){
            campoProduto -> setCurrentIndex(i);
            break;
            }
        }

        mensagem->setText("item de venda encontrado!");

    } catch(const exception& e) {

        mensagem->setText(
            string("Erro ao buscar item de venda: ") + e.what()
        );

    }

});
    

botaoAtualizar -> clicked().connect([=]() {

    try {

            int id = stoi(campoId -> text().toUTF8());
            int qtd = stoi(campoQuantidade -> text().toUTF8());
            int indiceVenda = campoVenda -> currentIndex();
            int indiceProduto = campoProduto -> currentIndex();

            if (indiceVenda < 0 || indiceVenda >= static_cast<int>(idVenda.size())) {
            throw invalid_argument("Selecione uma venda!");
            }

            int id_venda = idVenda[indiceVenda];



            if (indiceProduto < 0 || indiceProduto >= static_cast<int>(idProduto.size())) {
            throw invalid_argument("Selecione um produto!");
            }

            int id_produto = idProduto[indiceProduto];

            if(qtd <= 0){
               throw invalid_argument("A quantidade tem que ser maior que zero");
            }

            ServiceVendaItem::vendaItem_atualizar(id, id_venda, id_produto, qtd);

            mensagem -> setText("item de venda atualizado com sucesso!");

            campoId->setText("");
            campoQuantidade -> setText("");



            if(!idVenda.empty()){
               campoVenda -> setCurrentIndex(0); 
            }

        } catch(const exception& e){

          mensagem -> setText(string("Erro ao atualizar vendaItem: ") + e.what());
        }

});

botaoExcluir -> clicked().connect([=](){

        try{

            int id = stoi(campoId -> text().toUTF8());
            ServiceVendaItem::vendaItem_excluir(id);
            mensagem -> setText("Item de venda excluido com sucesso");

            atualizarTabela();

            campoId -> setText("");
            campoQuantidade -> setText("");


             if(!idVenda.empty()){
               campoVenda -> setCurrentIndex(0); 
             }

            if(!idProduto.empty()){
               campoProduto -> setCurrentIndex(0); 
             }

        } catch(const exception& e){
          mensagem -> setText(
            string("Erro ao excluir item de Venda: ") + e.what()
          );
        }


});

    atualizarTabela();

}

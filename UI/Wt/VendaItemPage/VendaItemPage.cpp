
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

    addWidget(make_unique<Wt::WLabel>("Venda:"));
    auto campoVenda = addWidget(make_unique<Wt::WComboBox>());
    addWidget(make_unique<Wt::WBreak>());

    addWidget(make_unique<Wt::WLabel>("Produto:"));
    auto campoProduto = addWidget(make_unique<Wt::WComboBox>());
    addWidget(make_unique<Wt::WBreak>());

    addWidget(make_unique<Wt::WLabel>("Quantidade:"));
    auto campoQuantidade = addWidget(make_unique<Wt::WLineEdit>());
    addWidget(make_unique<Wt::WBreak>());

    addWidget(make_unique<Wt::WLabel>("Preço unitario:"));
    auto campoPrecoUnit = addWidget(make_unique<Wt::WLineEdit>());
    addWidget(make_unique<Wt::WBreak>());

   vector<Venda> vendas = ServiceVenda::venda_Listar();
   vector<int> idVenda;
    
    for(const Venda& venda: vendas){

        campoVenda -> addItem("Venda " + to_string(venda.getId()));
        idVenda.push_back(venda.getId());
    }

    vector<Produto> produtos = ServiceProduto::produto_listar();
    vector<int> idProduto;
    
    for(const Produto& produto: produtos){

        campoProduto -> addItem(produto.getDescricao());
        idProduto.push_back(produto.getId());
    }

    auto botaoCadastrar = addWidget(
        make_unique<Wt::WPushButton>("Cadastrar itens de venda")
    );

    addWidget(make_unique<Wt::WBreak>());

    auto botaoBuscar = addWidget(
        make_unique<Wt::WPushButton>("Buscar itens de venda")
    );

    addWidget(make_unique<Wt::WBreak>());

    auto botaoAtualizar = addWidget(
        make_unique<Wt::WPushButton>("Atualizar itens de venda")
    );

    addWidget(make_unique<Wt::WBreak>());

    auto botaoExcluir = addWidget(
        make_unique<Wt::WPushButton>("Excluir itens de venda")
    );

    addWidget(make_unique<Wt::WBreak>());
    addWidget(make_unique<Wt::WBreak>());

    auto mensagem = addWidget(make_unique<Wt::WText>(""));

    auto areaTabela = addWidget(
        make_unique<Wt::WContainerWidget>()
    );

    addWidget(make_unique<Wt::WBreak>());
    addWidget(make_unique<Wt::WBreak>());
    
   /*auto atualizarTabela = [areaTabela]() {

        areaTabela->clear();

        auto vendas = ServiceVenda::venda_Listar();

        auto clientes = ServiceCliente::cliente_listar();

        auto tabela = areaTabela->addWidget(
            make_unique<Wt::WTable>()
        );

        tabela->setStyleClass("minhaTabela");
        tabela->setWidth(Wt::WLength("40%"));
        
        tabela->elementAt(0, 0)->addWidget(
            make_unique<Wt::WText>("ID")
        );

        tabela->elementAt(0, 1)->addWidget(
            make_unique<Wt::WText>("Cliente")
        );

        tabela->elementAt(0, 2)->addWidget(
            make_unique<Wt::WText>("Total")
        );

        tabela->elementAt(0, 3)->addWidget(
            make_unique<Wt::WText>("Carrinho")
        );

       tabela->elementAt(0, 4)->addWidget(
            make_unique<Wt::WText>("Data")
        );

        int linha = 1;
          
        for (const auto& venda : vendas) {

            time_t tempo = chrono::system_clock::to_time_t(venda.getData());

            tm* dataFormatada = localtime(&tempo);

            ostringstream dataString;

            dataString << put_time(dataFormatada, "%d/%m/%Y %H:%M");


            tabela->elementAt(linha, 0)->addWidget(
                make_unique<Wt::WText>(to_string(venda.getId()))
            );

            string descricaoCliente = "Cliente não encontrado!";

           for(const auto& cliente: clientes){

            if(cliente.getId() == venda.getIdCliente()){

                descricaoCliente = cliente.getNome();
                break;
                }
            }

            tabela->elementAt(linha, 1)->addWidget(
                make_unique<Wt::WText>(descricaoCliente)
            );

            tabela->elementAt(linha, 2)->addWidget(
                make_unique<Wt::WText>(to_string(venda.getTotal()))
            );

            tabela->elementAt(linha, 3)->addWidget(
                make_unique<Wt::WText>(venda.getCarrinho() ? "sim" : "nao")
            );

            tabela->elementAt(linha, 4)->addWidget(
            make_unique<Wt::WText>(dataString.str())
);

            linha++;
        }
    };

     botaoCadastrar->clicked().connect([=]() {

        try {

            int id = stoi(campoId->text().toUTF8());
            int indiceCliente = campoCliente ->currentIndex();

             if (indiceCliente < 0 || indiceCliente >=
                static_cast<int>(idCliente.size())) {

                throw invalid_argument("Selecione um Cliente!");
            }

            int id_cliente = idCliente[indiceCliente];

            ServiceVenda::venda_inserir(id, id_cliente);

            mensagem->setText("venda cadastrado com sucesso!");

            campoId->setText("");
           atualizarTabela();
        }
        catch(const exception& e) {

            mensagem->setText(
                string("Erro ao cadastrar venda: ") + e.what()
            );
        }
    });

    botaoBuscar->clicked().connect([=]() {

    try {
        int id = stoi(campoId->text().toUTF8());

        Venda venda = ServiceVenda::venda_listar_id(id);

        campoTotal -> setText(to_string(venda.getTotal()));

        int idClienteVenda = venda.getIdCliente();

        for(size_t i = 0; i < idCliente.size(); i++){

            if(idCliente[i] == idClienteVenda){
            campoCliente -> setCurrentIndex(i);
            break;
            }
        }

        mensagem->setText("Cliente encontrado!");

    } catch(const exception& e) {

        mensagem->setText(
            string("Erro ao buscar cliente: ") + e.what()
        );

    }

});
    

botaoAtualizar -> clicked().connect([=]() {

    try {

            int id = stoi(campoId -> text().toUTF8());
            double Total = stod(campoTotal ->text().toUTF8());
            int indiceCliente = campoCliente -> currentIndex();

            if (indiceCliente < 0 || indiceCliente >= static_cast<int>(idCliente.size())) {
            throw invalid_argument("Selecione um Cliente!");
            }

            int id_cliente = idCliente[indiceCliente];

            ServiceVenda::venda_atualizar(id, id_cliente, Total);

            mensagem -> setText("venda atualizado com sucesso!");

            campoId->setText("");
            campoTotal->setText("");

            if(!idCliente.empty()){
               campoCliente -> setCurrentIndex(0); 
            }

            atualizarTabela();

        } catch(const exception& e){

          mensagem -> setText(string("Erro ao atualizar venda: ") + e.what());
        }

});

botaoExcluir -> clicked().connect([=](){

        try{

            int id = stoi(campoId -> text().toUTF8());
            ServiceVenda::venda_excluir(id);
            mensagem -> setText("venda excluido com sucesso");

            atualizarTabela();

            campoId -> setText("");
            campoTotal -> setText("");

             if(!idCliente.empty()){
               campoCliente -> setCurrentIndex(0); 
             }

        } catch(const exception& e){
          mensagem -> setText(
            string("Erro ao excluir Venda: ") + e.what()
          );
        }


});

    atualizarTabela();

*/
    
}


#include "VendaPage.hpp"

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

#include "../../../service/ServiceVenda/serviceVenda.hpp"
#include "../../../service/ServiceCliente/serviceCliente.hpp"

#include <string>
#include <vector>
#include <stdexcept>
#include <memory>

using namespace std;

VendaPage::VendaPage() {

    addWidget(make_unique<Wt::WText>(
        "<h2>Gerenciamento de vendas</h2>"
    ));

    addWidget(make_unique<Wt::WBreak>());

    addWidget(make_unique<Wt::WLabel>("ID:"));
    auto campoId = addWidget(make_unique<Wt::WLineEdit>());
    addWidget(make_unique<Wt::WBreak>());

    addWidget(make_unique<Wt::WLabel>("Total:"));
    auto campoTotal = addWidget(make_unique<Wt::WLineEdit>());
    addWidget(make_unique<Wt::WBreak>());

    addWidget(make_unique<Wt::WLabel>("Cliente:"));
    auto campoCliente = addWidget(make_unique<Wt::WComboBox>());
    addWidget(make_unique<Wt::WBreak>());

    vector<Cliente> clientes = ServiceCliente::cliente_listar();
    vector<int> idCliente;
    
    for(const Cliente& cliente: clientes){

        campoCliente -> addItem(cliente.getNome());
        idCliente.push_back(cliente.getId());
    }

    auto botaoCadastrar = addWidget(
        make_unique<Wt::WPushButton>("Cadastrar venda")
    );

    addWidget(make_unique<Wt::WBreak>());

    auto botaoBuscar = addWidget(
        make_unique<Wt::WPushButton>("Buscar venda")
    );

    addWidget(make_unique<Wt::WBreak>());

    auto botaoAtualizar = addWidget(
        make_unique<Wt::WPushButton>("Atualizar venda")
    );

    addWidget(make_unique<Wt::WBreak>());

    auto botaoExcluir = addWidget(
        make_unique<Wt::WPushButton>("Excluir venda")
    );

    addWidget(make_unique<Wt::WBreak>());
    addWidget(make_unique<Wt::WBreak>());

    addWidget(make_unique<Wt::WLabel>("Venda para distribuir:"));

    auto campoDistribuir = addWidget(
        make_unique<Wt::WComboBox>()
    );

    addWidget(make_unique<Wt::WBreak>());

    addWidget(make_unique<Wt::WLabel>("Entregador: "));

    auto campoEntregador = addWidget(
        make_unique<Wt::WComboBox>()
    );

    vector<int> idDistribuirVendas;

    for (const Venda& venda: ServiceVenda::venda_Listar()){

        if(!venda.getCarrinho() && 
           venda.getIdEntregador() == 0 && 
           !venda.getEntregue()){

            ostringstream descricao;
            descricao << "Venda #" << venda.getId() <<
                " R$ " << fixed << setprecision(2) <<
                venda.getTotal(); 

            campoDistribuir -> addItem(descricao.str());
            idDistribuirVendas.push_back(venda.getId());   
           }

    }

    vector<int> idEntregadores;

    for(const Cliente& cliente: clientes){
    
        if(cliente.getFuncao() == "entregador"){
           campoEntregador -> addItem(cliente.getNome()); 
           idEntregadores.push_back(cliente.getId()); 
        }

    }

    addWidget(make_unique<Wt::WBreak>());

    auto botaoDistribuir = addWidget(
        make_unique<Wt::WPushButton>("Distribuir entrega")
    );

    addWidget(make_unique<Wt::WBreak>());

    auto mensagem = addWidget(make_unique<Wt::WText>(""));

    auto areaTabela = addWidget(
        make_unique<Wt::WContainerWidget>()
    );

    addWidget(make_unique<Wt::WBreak>());
    addWidget(make_unique<Wt::WBreak>());
    
    auto atualizarTabela = [areaTabela]() {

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

            stringstream total;
            total << fixed << setprecision(2) << venda.getTotal();

            tabela->elementAt(linha, 2)->addWidget(
                make_unique<Wt::WText>(total.str())
            );

            tabela->elementAt(linha, 3)->addWidget(
                make_unique<Wt::WText>(venda.getCarrinho() ? "Carrinho aberto" : "Compra finalizada")
            );

            tabela->elementAt(linha, 4)->addWidget(
            make_unique<Wt::WText>(dataString.str())
);

            linha++;
        }
    };

    botaoDistribuir -> clicked().connect([=](){

        try{

            int indiceVenda = campoDistribuir -> currentIndex();
            int indiceEntregador = campoEntregador -> currentIndex();

            if(indiceVenda < 0 || indiceEntregador < 0){
                throw invalid_argument("Selecione uma venda e um entregador!");
            }

            int idVenda = idDistribuirVendas.at(indiceVenda);
            int idEntregador = idEntregadores.at(indiceEntregador);

            ServiceVenda::venda_distribuir(idVenda, idEntregador);
            mensagem -> setText("Entrega distribuida com sucesso!");
        }catch(const exception& e){
            mensagem -> setText(string("Erro: ") + e.what());
        }

    });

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
       try{
        atualizarTabela();
    } catch(const exception& e){
        mensagem->setText(
        string("Erro ao listar vendas: ") + e.what()
    ); 
    }
}

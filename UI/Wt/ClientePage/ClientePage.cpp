
#include "ClientePage.hpp"

#include <Wt/WText.h>
#include <Wt/WLineEdit.h>
#include <Wt/WPushButton.h>
#include <Wt/WLabel.h>
#include <Wt/WBreak.h>
#include <Wt/WTable.h>
#include <Wt/WPasswordEdit.h>
#include <Wt/WComboBox.h>

#include "../../../service/ServiceCliente/serviceCliente.hpp"

#include <string>
#include <stdexcept>
#include <memory>

using namespace std;

ClientePage::ClientePage() {

    addWidget(make_unique<Wt::WText>(
        "<h2>Gerenciamento de Clientes</h2>"
    ));

    addWidget(make_unique<Wt::WBreak>());

    addWidget(make_unique<Wt::WLabel>("ID:"));
    auto campoId = addWidget(make_unique<Wt::WLineEdit>());
    addWidget(make_unique<Wt::WBreak>());

    addWidget(make_unique<Wt::WLabel>("Nome:"));
    auto campoNome = addWidget(make_unique<Wt::WLineEdit>());
    addWidget(make_unique<Wt::WBreak>());

    addWidget(make_unique<Wt::WLabel>("Email:"));
    auto campoEmail = addWidget(make_unique<Wt::WLineEdit>());
    addWidget(make_unique<Wt::WBreak>());

    addWidget(make_unique<Wt::WLabel>("Telefone:"));
    auto campoFone = addWidget(make_unique<Wt::WLineEdit>());
    addWidget(make_unique<Wt::WBreak>());

    addWidget(make_unique<Wt::WLabel>("Senha:"));
    auto campoSenha = addWidget(make_unique<Wt::WPasswordEdit>());

    addWidget(make_unique<Wt::WBreak>());

    addWidget(make_unique<Wt::WLabel>("Funcao:"));
    auto campoFuncao = addWidget(make_unique<Wt::WComboBox>());
    campoFuncao -> addItem("admin");
    campoFuncao -> addItem("cliente");
    campoFuncao -> addItem("entregador");
    addWidget(make_unique<Wt::WBreak>());

    auto botaoCadastrar = addWidget(
        make_unique<Wt::WPushButton>("Cadastrar cliente")
    );

    addWidget(make_unique<Wt::WBreak>());

    auto botaoBuscar = addWidget(
        make_unique<Wt::WPushButton>("Buscar Cliente")
    );

    addWidget(make_unique<Wt::WBreak>());

    auto botaoAtualizar = addWidget(
        make_unique<Wt::WPushButton>("Atualizar Cliente")
    );

    addWidget(make_unique<Wt::WBreak>());

    auto botaoExcluir = addWidget(
        make_unique<Wt::WPushButton>("Excluir cliente")
    );

    addWidget(make_unique<Wt::WBreak>());
   
    auto campoFiltro = addWidget(
        make_unique<Wt::WComboBox>()
    );

    campoFiltro -> addItem("Todos");
    campoFiltro -> addItem("Clientes");
    campoFiltro -> addItem("Entregadores");

    auto botaoFiltrar = addWidget(
        make_unique<Wt::WPushButton>("Filtrar")
    );

    addWidget(make_unique<Wt::WBreak>());
    addWidget(make_unique<Wt::WBreak>());

    auto mensagem = addWidget(make_unique<Wt::WText>(""));

    auto areaTabela = addWidget(
        make_unique<Wt::WContainerWidget>()
    );

    addWidget(make_unique<Wt::WBreak>());
    addWidget(make_unique<Wt::WBreak>());
    
    auto atualizarTabela = [areaTabela, campoFiltro]() {

        areaTabela->clear();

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
            make_unique<Wt::WText>("Nome")
        );

        tabela->elementAt(0, 2)->addWidget(
            make_unique<Wt::WText>("Email")
        );

        tabela->elementAt(0, 3)->addWidget(
            make_unique<Wt::WText>("Telefone")
        );

        tabela->elementAt(0, 4)->addWidget(
            make_unique<Wt::WText>("Função")
        );

        int linha = 1;

        for (const auto& cliente : clientes) {

            int filtro = campoFiltro -> currentIndex();

            bool mostrar = filtro == 0 || 
            (filtro == 1 && cliente.getFuncao() == "cliente") ||
            (filtro == 2 && cliente.getFuncao() == "entregador");
            
            if(!mostrar){
                continue;
            }

            tabela->elementAt(linha, 0)->addWidget(
                make_unique<Wt::WText>(to_string(cliente.getId()))
            );

            tabela->elementAt(linha, 1)->addWidget(
                make_unique<Wt::WText>(cliente.getNome())
            );

            tabela->elementAt(linha, 2)->addWidget(
                make_unique<Wt::WText>(cliente.getEmail())
            );

            tabela->elementAt(linha, 3)->addWidget(
                make_unique<Wt::WText>(cliente.getFone())
            );
            
            tabela->elementAt(linha, 4)->addWidget(
                make_unique<Wt::WText>(cliente.getFuncao())
            );

            linha++;
        }
    };

    botaoFiltrar -> clicked().connect([=](){
        atualizarTabela();
    });

    botaoCadastrar->clicked().connect([=]() {

        try {

            int id = stoi(campoId->text().toUTF8());

            string nome = campoNome->text().toUTF8();
            string email = campoEmail->text().toUTF8();
            string fone = campoFone->text().toUTF8();
            string senha = campoSenha -> text().toUTF8();
            string funcao = campoFuncao -> currentText().toUTF8();

            ServiceCliente::cliente_inserir(
                id, nome, email, fone, senha, funcao
            );

            mensagem->setText("Cliente cadastrado com sucesso!");

            atualizarTabela();

            campoId->setText("");
            campoNome->setText("");
            campoEmail->setText("");
            campoFone->setText("");

        }
        catch(const exception& e) {

            mensagem->setText(
                string("Erro ao cadastrar cliente: ") + e.what()
            );
        }
    });


botaoBuscar->clicked().connect([=]() {

    try {
        int id = stoi(campoId->text().toUTF8());

        Cliente cliente = ServiceCliente::cliente_listar_id(id);

        campoNome->setText(cliente.getNome());
        campoEmail->setText(cliente.getEmail());
        campoFone->setText(cliente.getFone());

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

            string nome = campoNome ->text().toUTF8();
            string email = campoEmail ->text().toUTF8();
            string fone = campoFone ->text().toUTF8();

            ServiceCliente::cliente_atualizar(id, nome, email, fone);
    
            mensagem -> setText("Cliente atualizado com sucesso!");

            atualizarTabela();
        } catch(const exception& e){
          mensagem -> setText(string("Erro ao atualizar cliente: ") + e.what());
        }

});

botaoExcluir -> clicked().connect([=](){

        try{

            int id = stoi(campoId -> text().toUTF8());
            ServiceCliente::cliente_excluir(id);
            mensagem -> setText("Cliente excluido com sucesso");

            atualizarTabela();

            campoId -> setText("");
            campoNome -> setText("");
            campoEmail -> setText("");
            campoFone -> setText("");
        } catch(const exception& e){
          mensagem -> setText(
            string("Erro ao excluir cliente: ") + e.what()
          );
        }


});

addWidget(make_unique<Wt::WBreak>());
    
    try{
        atualizarTabela();
    } catch(const exception& e){
        mensagem->setText(
        string("Erro ao listar Categoria: ") + e.what()
    ); 
    }
}

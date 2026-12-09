
#include "CategoriaPage.hpp"

#include <Wt/WText.h>
#include <Wt/WLineEdit.h>
#include <Wt/WPushButton.h>
#include <Wt/WLabel.h>
#include <Wt/WBreak.h>
#include <Wt/WTable.h>

#include "../../../service/ServiceCategoria/serviceCategoria.hpp"

#include <string>
#include <stdexcept>
#include <memory>

using namespace std;

CategoriaPage::CategoriaPage() {

    addWidget(make_unique<Wt::WText>(
        "<h2>Gerenciamento de categorias</h2>"
    ));

    addWidget(make_unique<Wt::WBreak>());

    addWidget(make_unique<Wt::WLabel>("ID:"));
    auto campoId = addWidget(make_unique<Wt::WLineEdit>());
    addWidget(make_unique<Wt::WBreak>());

    addWidget(make_unique<Wt::WLabel>("Descrição:"));
    auto campoDescricao = addWidget(make_unique<Wt::WLineEdit>());
    addWidget(make_unique<Wt::WBreak>());

    auto botaoCadastrar = addWidget(
        make_unique<Wt::WPushButton>("Cadastrar categoria")
    );

    addWidget(make_unique<Wt::WBreak>());

    auto botaoBuscar = addWidget(
        make_unique<Wt::WPushButton>("Buscar categoria")
    );

    addWidget(make_unique<Wt::WBreak>());

    auto botaoAtualizar = addWidget(
        make_unique<Wt::WPushButton>("Atualizar categoria")
    );

    addWidget(make_unique<Wt::WBreak>());

    auto botaoExcluir = addWidget(
        make_unique<Wt::WPushButton>("Excluir categoria")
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

        auto categorias = ServiceCategoria::categoria_listar();

        auto tabela = areaTabela->addWidget(
            make_unique<Wt::WTable>()
        );

        tabela->setStyleClass("minhaTabela");
        tabela->setWidth(Wt::WLength("40%"));
        
        tabela->elementAt(0, 0)->addWidget(
            make_unique<Wt::WText>("ID")
        );

        tabela->elementAt(0, 1)->addWidget(
            make_unique<Wt::WText>("Categoria")
        );

        int linha = 1;

        for (const auto& categoria : categorias) {

            tabela->elementAt(linha, 0)->addWidget(
                make_unique<Wt::WText>(to_string(categoria.getId()))
            );

            tabela->elementAt(linha, 1)->addWidget(
                make_unique<Wt::WText>(categoria.getDescricao())
            );

            linha++;
        }
    };

    botaoCadastrar->clicked().connect([=]() {

        try {

            int id = stoi(campoId->text().toUTF8());

            string Descricao = campoDescricao -> text().toUTF8();

            ServiceCategoria::categoria_inserir(
                id, Descricao
            );

            mensagem->setText("Categoria cadastrado com sucesso!");

            atualizarTabela();

            campoId->setText("");
            campoDescricao -> setText("");

        }
        catch(const exception& e) {

            mensagem->setText(
                string("Erro ao cadastrar categoria: ") + e.what()
            );
        }
    });


botaoBuscar->clicked().connect([=]() {

    try {
        int id = stoi(campoId->text().toUTF8());

        Categoria categoria = ServiceCategoria::categoria_listar_id(id);

        campoDescricao->setText(categoria.getDescricao());

        mensagem->setText("Categoria encontrado!");

    } catch(const exception& e) {

        mensagem->setText(
            string("Erro ao buscar categoria: ") + e.what()
        );

    }

});

botaoAtualizar -> clicked().connect([=]() {

    try {

            int id = stoi(campoId -> text().toUTF8());
            string Descricao = campoDescricao ->text().toUTF8();

            ServiceCategoria::categoria_atualizar(id, Descricao);
    
            mensagem -> setText("Categoria atualizado com sucesso!");

            atualizarTabela();

        } catch(const exception& e){
          mensagem -> setText(string("Erro ao atualizar categoria: ") + e.what());
        }

});

botaoExcluir -> clicked().connect([=](){

        try{

            int id = stoi(campoId -> text().toUTF8());
            ServiceCategoria::categoria_excluir(id);
            mensagem -> setText("Categoria excluido com sucesso");

            atualizarTabela();

            campoId -> setText("");
            campoDescricao -> setText("");
            
        } catch(const exception& e){
          mensagem -> setText(
            string("Erro ao excluir categoria: ") + e.what()
          );
        }


});
    
    try{
        atualizarTabela();
    } catch(const exception& e){
        mensagem->setText(
        string("Erro ao listar Categoria: ") + e.what()
    ); 
    }
}


#include "ProdutoPage.hpp"

#include <Wt/WText.h>
#include <Wt/WLineEdit.h>
#include <Wt/WPushButton.h>
#include <Wt/WLabel.h>
#include <Wt/WBreak.h>
#include <Wt/WComboBox.h>
#include <Wt/WTable.h>

#include "../../../service/ServiceProduto/serviceProduto.hpp"
#include "../../../service/ServiceCategoria/serviceCategoria.hpp"

#include <string>
#include <vector>
#include <stdexcept>
#include <memory>
#include <sstream>

using namespace std;

ProdutoPage::ProdutoPage() {

    addWidget(make_unique<Wt::WText>(
        "<h2>Gerenciamento de Produtos</h2>"
    ));

    addWidget(make_unique<Wt::WBreak>());

    addWidget(make_unique<Wt::WLabel>("ID:"));
    auto campoId = addWidget(make_unique<Wt::WLineEdit>());
    addWidget(make_unique<Wt::WBreak>());

    addWidget(make_unique<Wt::WLabel>("Descrição:"));
    auto campoDescricao = addWidget(make_unique<Wt::WLineEdit>());
    addWidget(make_unique<Wt::WBreak>());

    addWidget(make_unique<Wt::WLabel>("Preço:"));
    auto campoPreco = addWidget(make_unique<Wt::WLineEdit>());
    addWidget(make_unique<Wt::WBreak>());

    addWidget(make_unique<Wt::WLabel>("Estoque:"));
    auto campoEstoque = addWidget(make_unique<Wt::WLineEdit>());
    addWidget(make_unique<Wt::WBreak>());

    addWidget(make_unique<Wt::WLabel>("Categoria:"));
    auto campoCategoria = addWidget(make_unique<Wt::WComboBox>());
    addWidget(make_unique<Wt::WBreak>());
    
    addWidget(make_unique<Wt::WLabel>("Imagem:"));
    auto campoImagem = addWidget(make_unique<Wt::WLineEdit>());
    addWidget(make_unique<Wt::WBreak>());

    vector<Categoria> categorias = ServiceCategoria::categoria_listar();
    vector<int> idCategoria;
    
    for(const Categoria& categoria: categorias){

        campoCategoria -> addItem(categoria.getDescricao());
        idCategoria.push_back(categoria.getId());
    }

    auto botaoCadastrar = addWidget(
        make_unique<Wt::WPushButton>("Cadastrar Produto")
    );

    addWidget(make_unique<Wt::WBreak>());

    auto botaoBuscar = addWidget(
        make_unique<Wt::WPushButton>("Buscar Produto")
    );

    addWidget(make_unique<Wt::WBreak>());

    auto botaoAtualizar = addWidget(
        make_unique<Wt::WPushButton>("Atualizar Produto")
    );

    addWidget(make_unique<Wt::WBreak>());

    auto botaoExcluir = addWidget(
        make_unique<Wt::WPushButton>("Excluir Produto")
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

        auto produtos = ServiceProduto::produto_listar();

        auto categorias = ServiceCategoria::categoria_listar();

        auto tabela = areaTabela->addWidget(
            make_unique<Wt::WTable>()
        );

        tabela->setStyleClass("minhaTabela");
        tabela->setWidth(Wt::WLength("60%"));
        
        tabela->elementAt(0, 0)->addWidget(
            make_unique<Wt::WText>("ID")
        );

        tabela->elementAt(0, 1)->addWidget(
            make_unique<Wt::WText>("Descrição")
        );

        tabela->elementAt(0, 2)->addWidget(
            make_unique<Wt::WText>("Preço")
        );

        tabela->elementAt(0, 3)->addWidget(
            make_unique<Wt::WText>("Estoque")
        );

       tabela->elementAt(0, 4)->addWidget(
            make_unique<Wt::WText>("Categoria")
        );

        int linha = 1;
          
        for (const auto& produto : produtos) {

            tabela->elementAt(linha, 0)->addWidget(
                make_unique<Wt::WText>(to_string(produto.getId()))
            );

            tabela->elementAt(linha, 1)->addWidget(
                make_unique<Wt::WText>(produto.getDescricao())
            );

            stringstream preco;
            preco << fixed << setprecision(2) << produto.getPreco();

            tabela->elementAt(linha, 2)->addWidget(
                make_unique<Wt::WText>(preco.str())
            );

            tabela->elementAt(linha, 3)->addWidget(
                make_unique<Wt::WText>(to_string(produto.getEstoque()))
            );

            string descricaoCate = "Categoria não encontrada!";

           for(const auto& categoria: categorias){

            if(categoria.getId() == produto.getIdCategoria()){

                descricaoCate = categoria.getDescricao();
                break;
                }
            }
            
            tabela->elementAt(linha, 4)->addWidget(
            make_unique<Wt::WText>(descricaoCate)
            );

            linha++;
        }
    };

    botaoCadastrar->clicked().connect([=]() {

        try {

            int id = stoi(campoId->text().toUTF8());

            string descricao = campoDescricao->text().toUTF8();
            double preco = stod(campoPreco->text().toUTF8());
            int estoque = stoi(campoEstoque->text().toUTF8());
            int indiceCategoria = campoCategoria->currentIndex();
            string imagem = campoImagem -> text().toUTF8();

             if (indiceCategoria < 0 ||
                static_cast<size_t>(indiceCategoria) >= idCategoria.size()) {

                throw invalid_argument("Selecione uma categoria!");
            }

            int id_categoria = idCategoria[indiceCategoria];

            ServiceProduto::produto_inserir(
                id, id_categoria, estoque, descricao, preco, imagem
            );

            mensagem->setText("Produto cadastrado com sucesso!");

            atualizarTabela();

            campoId->setText("");
            campoDescricao->setText("");
            campoPreco->setText("");
            campoEstoque->setText("");
            campoImagem -> setText("");
            if(!idCategoria.empty()){
               campoCategoria -> setCurrentIndex(0); 
            }
        }
        catch(const exception& e) {

            mensagem->setText(
                string("Erro ao cadastrar produto: ") + e.what()
            );
        }
    });

    botaoBuscar->clicked().connect([=]() {

    try {
        int id = stoi(campoId->text().toUTF8());

        Produto produto = ServiceProduto::produto_listar_id(id);

        campoDescricao->setText(produto.getDescricao());
        campoPreco->setText(to_string(produto.getPreco()));
        campoEstoque->setText(to_string(produto.getEstoque()));
        campoImagem -> setText(produto.getImagem());

        int idCategoriaProd = produto.getIdCategoria();

        for(size_t i = 0; i < idCategoria.size(); i++){

            if(idCategoria[i] == idCategoriaProd){
            campoCategoria -> setCurrentIndex(i);
            break;
            }
        }

        mensagem->setText("Produto encontrado!");

    } catch(const exception& e) {

        mensagem->setText(
            string("Erro ao buscar produto: ") + e.what()
        );

    }

});
    

botaoAtualizar -> clicked().connect([=]() {

    try {

            int id = stoi(campoId -> text().toUTF8());

            string descricao = campoDescricao ->text().toUTF8();
            double preco = stod(campoPreco ->text().toUTF8());
            int estoque = stoi(campoEstoque ->text().toUTF8());
            string imagem = campoImagem -> text().toUTF8();

            int indiceCategoria = campoCategoria -> currentIndex();

            if (indiceCategoria < 0 ||
            static_cast<size_t>(indiceCategoria) >= idCategoria.size()) {
            throw invalid_argument("Selecione uma categoria!");
            }

            int id_categoria = idCategoria[indiceCategoria];

             ServiceProduto::produto_atualizar(
                 id, id_categoria, estoque, descricao, preco, imagem
             );

            mensagem -> setText("Produto atualizado com sucesso!");

            campoId->setText("");
            campoDescricao->setText("");
            campoPreco->setText("");
            campoEstoque->setText("");
            campoImagem->setText("");
            if(!idCategoria.empty()){
               campoCategoria -> setCurrentIndex(0); 
            }

            atualizarTabela();
        } catch(const exception& e){
          mensagem -> setText(string("Erro ao atualizar Produto: ") + e.what());
        }

});

botaoExcluir -> clicked().connect([=](){

        try{

            int id = stoi(campoId -> text().toUTF8());
            ServiceProduto::produto_excluir(id);
            mensagem -> setText("Produto excluido com sucesso");

            atualizarTabela();

            campoId -> setText("");
            campoDescricao -> setText("");
            campoPreco -> setText("");
            campoEstoque -> setText("");

             if(!idCategoria.empty()){
               campoCategoria -> setCurrentIndex(0); 
            }

        } catch(const exception& e){
          mensagem -> setText(
            string("Erro ao excluir produto: ") + e.what()
          );
        }


});

    atualizarTabela();
}
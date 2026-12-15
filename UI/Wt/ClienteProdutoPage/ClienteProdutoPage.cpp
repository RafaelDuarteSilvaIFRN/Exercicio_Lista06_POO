#include "ClienteProdutoPage.hpp"

#include <Wt/WText.h>
#include <Wt/WBreak.h>
#include <Wt/WComboBox.h>
#include <Wt/WPushButton.h>
#include <Wt/WTable.h>
#include <Wt/WContainerWidget.h>
#include <Wt/WImage.h>

#include "../../../service/ServiceProduto/serviceProduto.hpp"
#include "../../../service/ServiceCategoria/serviceCategoria.hpp"
#include "../../../service/ServiceVenda/serviceVenda.hpp"
#include "../../../service/ServiceVendaItem/serviceVendaItem.hpp"

#include <string>
#include <vector>
#include <sstream>

using namespace std;

ClienteProdutoPage::ClienteProdutoPage(int id){

    addWidget(make_unique<Wt::WText>("Categoria: "));

    auto campoCategoria = addWidget(make_unique<Wt::WComboBox>());

    auto mensagem = addWidget(
        make_unique<Wt::WText>("")
    );

    campoCategoria -> addItem("Todas as categorias");

    vector<int> idCategorias;

    try{

        for(const Categoria& categoria : ServiceCategoria::categoria_listar()){

            campoCategoria -> addItem(categoria.getDescricao());
            idCategorias.push_back(categoria.getId());

        }

    } catch(const exception& e){
        mensagem -> setText(
            string("Erro ao carregar categorias: ") + e.what()
        );
    }

    addWidget(make_unique<Wt::WBreak>());
    
    auto botaoFiltro = addWidget(make_unique<Wt::WPushButton>("Filtrar"));
    addWidget(make_unique<Wt::WBreak>());

    addWidget(make_unique<Wt::WText>("<h2>Meus Produtos!</h2>"));
    addWidget(make_unique<Wt::WBreak>());

    auto areaTabela = addWidget(make_unique<Wt::WContainerWidget>());

    auto atualizarTabela = [=](){

        try{

            areaTabela -> clear();
            vector<Produto> produtos = ServiceProduto::produto_listar();

            int indice = campoCategoria -> currentIndex();

            if(indice > 0){
                int idSelecionar = idCategorias[indice - 1];
                vector<Produto> filtrados;
                
                for(const Produto& produto: produtos){
                    if(produto.getIdCategoria() == idSelecionar){
                    filtrados.push_back(produto); 
                    }
                }
                produtos = filtrados;
            }
        
            if(produtos.empty()){

            areaTabela -> addWidget(
                    make_unique<Wt::WText>("Nenhum Produto cadastrado!")
                );
                return;
        }

            auto tabela = areaTabela -> addWidget(make_unique<Wt::WTable>());
            tabela -> setStyleClass("MinhaTabela");
            tabela -> setWidth(Wt::WLength("40%"));

            tabela -> elementAt(0, 0) -> addWidget(make_unique<Wt::WText>("Foto"));
            tabela -> elementAt(0, 1) -> addWidget(make_unique<Wt::WText>("Produto"));
            tabela -> elementAt(0, 2) -> addWidget(make_unique<Wt::WText>("Preço"));
            tabela -> elementAt(0, 3) -> addWidget(make_unique<Wt::WText>("Estoque"));
            tabela -> elementAt(0, 4) -> addWidget(make_unique<Wt::WText>("Ação"));

            int linha = 1;

            auto mensagem = addWidget(make_unique<Wt::WText>(""));

            for(const Produto& produto: produtos){

                if(!produto.getImagem().empty()){
                   auto foto = tabela -> elementAt(linha, 0) -> addWidget(
                    make_unique<Wt::WImage>(produto.getImagem()));

                    foto -> setWidth(Wt::WLength("110px"));
                } else{
                    tabela->elementAt(linha, 0)->addWidget(
                    make_unique<Wt::WText>("Sem foto")
                    );
                }

                stringstream preco;
                preco << fixed << setprecision(2) << produto.getPreco();

                tabela -> elementAt(linha, 1) -> addWidget(
                    make_unique<Wt::WText>(produto.getDescricao()));
                
                tabela -> elementAt(linha, 2) -> addWidget(
                    make_unique<Wt::WText>("R$ " + preco.str()));
                
                tabela -> elementAt(linha, 3) -> addWidget(
                    make_unique<Wt::WText>(to_string(produto.getEstoque())));
                
                auto botaoAdd = tabela -> elementAt(linha, 4) -> addWidget(
                    make_unique<Wt::WPushButton>("Adicionar ao carrinho"));
              
                botaoAdd -> clicked().connect([idCliente = id, idProduto = produto.getId(), mensagem](){

                   try{ 
                
                        int idCarrinho = ServiceVenda::venda_CriarCarrinho(idCliente);
                        ServiceVendaItem::vendaItem_adicionarUnidade(idCarrinho, idProduto);
                        mensagem -> setText("Produto adicionado ao carrinho!");
                    }catch(const exception& e){
                        mensagem -> setText(string("Erro: ") + e.what());
                    }

                });

                linha++;
            }
        } catch(const exception& e){
            areaTabela -> clear();

            mensagem->setText(
            string("Erro ao carregar produtos: ") + e.what()
            );
           
        }
    };

    botaoFiltro -> clicked().connect([=](){
        atualizarTabela();
    });

    atualizarTabela();
}
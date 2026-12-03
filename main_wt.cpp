
#include <Wt/WApplication.h>
#include <Wt/WServer.h>
#include <Wt/WContainerWidget.h>
#include <Wt/WText.h>
#include <Wt/WPushButton.h>
#include <Wt/WBreak.h>

#include <memory>
#include <string>

#include "UI/Wt/ClientePage/ClientePage.hpp"
#include "UI/Wt/ProdutoPage/ProdutoPage.hpp"
#include "UI/Wt/CategoriaPage/CategoriaPage.hpp"
#include "UI/Wt/VendaPage/VendaPage.hpp"
#include "UI/Wt/VendaItemPage/VendaItemPage.hpp"

using namespace std;

class MinhaAplicacao : public Wt::WApplication {
public:
    MinhaAplicacao(const Wt::WEnvironment& env)
        : Wt::WApplication(env) {

        setTitle("Sistema de Comércio");

        root()->addWidget(
            make_unique<Wt::WText>("<h1>Sistema de Comércio</h1>")
        );

        root()->addWidget(
            make_unique<Wt::WText>("Selecione um módulo:")
        );

        root()->addWidget(make_unique<Wt::WBreak>());
        
        auto conteudo = root()->addWidget(
            make_unique<Wt::WContainerWidget>()
        );

        auto criarBotao = [this, conteudo](const string& nome) {

            auto botao = root()->addWidget(
                make_unique<Wt::WPushButton>(nome)
            );

            botao->clicked().connect([conteudo, nome]() {

                conteudo->clear();

                if (nome == "Clientes") {

                    conteudo->addWidget(
                        make_unique<ClientePage>()
                    );

                } else if(nome == "Produtos") {

                    conteudo -> addWidget (
                        make_unique<ProdutoPage>()
                    );

                } else if(nome == "Categorias"){

                      conteudo -> addWidget (
                        make_unique<CategoriaPage>()
                    );

                } else if(nome == "Vendas"){

                      conteudo -> addWidget (
                        make_unique<VendaPage>()
                    );

                }  else if(nome == "Itens de venda"){

                      conteudo -> addWidget (
                        make_unique<VendaItemPage>()
                    );

                }
            });

            root()->addWidget(make_unique<Wt::WBreak>());
        };

        criarBotao("Clientes");
        criarBotao("Vendas");
        criarBotao("Categorias");
        criarBotao("Produtos");
        criarBotao("Itens de venda");
    }
};

int main(int argc, char** argv) {

    return Wt::WRun(argc, argv,
        [](const Wt::WEnvironment& env) {
            return make_unique<MinhaAplicacao>(env);
        }
    );
}

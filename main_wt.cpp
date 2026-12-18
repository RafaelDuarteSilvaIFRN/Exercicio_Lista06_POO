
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
#include "UI/Wt/ClienteProdutoPage/ClienteProdutoPage.hpp"
#include "UI/Wt/CategoriaPage/CategoriaPage.hpp"
#include "UI/Wt/VendaPage/VendaPage.hpp"
#include "UI/Wt/VendaItemPage/VendaItemPage.hpp"
#include "UI/Wt/CadastroPage/CadastroPage.hpp"
#include "UI/Wt/LoginPage/LoginPage.hpp"
#include "UI/Wt/MinhasComprasPage/MinhasComprasPage.hpp" 
#include "UI/Wt/CarrinhoPage/CarrinhoPage.hpp"
#include "service/ServiceCliente/serviceCliente.hpp"
#include "UI/Wt/EntregadorPage/EntregadorPage.hpp"

using namespace std;

class MinhaAplicacao : public Wt::WApplication {

private:

    int idCliente = 0;
    string funcaoUsuario;

public:
    MinhaAplicacao(const Wt::WEnvironment& env)
        :Wt::WApplication(env) {

        ServiceCliente::cliente_admin();    
        setTitle("Sistema de comercio");

        auto telaBotoes = root() -> addWidget(
            make_unique<Wt::WContainerWidget>()
        );

        telaBotoes -> hide();

        auto telaInicio = root() -> addWidget(
            make_unique<Wt::WContainerWidget>()
        );
  
        telaInicio -> addWidget(
        make_unique<Wt::WText>("<h1>Sistema de comercio</h1>"));
        
        telaInicio -> addWidget(
        make_unique<Wt::WText>("Bem-vindo! escolha uma opção:"));

        telaInicio -> addWidget(make_unique<Wt::WBreak>());

        auto botaoCadastro = telaInicio -> addWidget(
            make_unique<Wt::WPushButton>("Criar conta")
        );

        auto botaoLogin = telaInicio -> addWidget(
            make_unique<Wt::WPushButton>("Entrar")
        );

        auto conteudo = root() -> addWidget(
        make_unique<Wt::WContainerWidget>());

        botaoCadastro -> clicked().connect([conteudo](){
            conteudo -> clear();

            conteudo -> addWidget(
                make_unique<CadastroPage>()
            );
        });

        root() -> addWidget(make_unique<Wt::WBreak>());

        botaoLogin -> clicked().connect([conteudo, telaInicio, telaBotoes, this](){
           
            conteudo -> clear();

            conteudo -> addWidget(
                make_unique<LoginPage>(

                [this, conteudo, telaInicio, telaBotoes](int id, string adm){

                    idCliente = id;
                    funcaoUsuario = adm;

                    telaInicio -> hide();
                    telaBotoes -> show();
                    conteudo -> clear();
                    if(funcaoUsuario == "admin"){       

                        telaBotoes -> addWidget(make_unique<Wt::WText>("<h2>Painel do admin</h2>"));

                        auto botaoClientes = telaBotoes -> addWidget(
                            make_unique<Wt::WPushButton>("Gerenciar clientes")
                        );

                        auto botaoCategorias = telaBotoes -> addWidget(
                            make_unique<Wt::WPushButton>("Gerenciar categorias")
                        );

                        auto botaoProdutos = telaBotoes -> addWidget(
                            make_unique<Wt::WPushButton>("Gerenciar produtos")
                        );

                        auto botaoVendas = telaBotoes -> addWidget(
                            make_unique<Wt::WPushButton>("Gerenciar vendas")
                        );

                        auto botaoItemVendas = telaBotoes -> addWidget(
                            make_unique<Wt::WPushButton>("Gerenciar itens de venda")
                        );


                        botaoClientes -> clicked().connect([conteudo](){
                                conteudo -> clear();
                                conteudo -> addWidget(make_unique<Wt::WText>("<h2>Meus Dados</h2>"));
                                conteudo -> addWidget(make_unique<ClientePage>());
                        });

                        botaoProdutos -> clicked().connect([conteudo](){
                            conteudo -> clear();
                            conteudo -> addWidget(make_unique<Wt::WText>("<h2>Meus Dados</h2>"));
                            conteudo -> addWidget(make_unique<ProdutoPage>());
                        });

                        botaoCategorias -> clicked().connect([conteudo](){
                            conteudo -> clear();
                            conteudo -> addWidget(make_unique<Wt::WText>("<h2>Meus Dados</h2>"));
                            conteudo -> addWidget(make_unique<CategoriaPage>());
                        }); 

                        botaoVendas -> clicked().connect([conteudo](){
                            conteudo -> clear();
                            conteudo -> addWidget(make_unique<Wt::WText>("<h2>Meus Dados</h2>"));
                            conteudo -> addWidget(make_unique<VendaPage>());

                        });

                        botaoItemVendas -> clicked().connect([conteudo](){
                            conteudo -> clear();
                            conteudo -> addWidget(make_unique<Wt::WText>("<h2>Meus Dados</h2>"));
                            conteudo -> addWidget(make_unique<VendaItemPage>());
                        });


                    } else if(funcaoUsuario == "entregador"){
                        
                        telaBotoes -> clear();
                        telaBotoes -> show();

                        telaBotoes -> addWidget(
                            make_unique<Wt::WText>("<h2>Painel do Entregador</h2>"));
                        
                        auto botaoPerfil = telaBotoes -> addWidget(
                            make_unique<Wt::WPushButton>("Meus dados"));

                       botaoPerfil -> clicked().connect([conteudo, id = this -> idCliente](){
                            conteudo -> clear();
                            conteudo -> addWidget(make_unique<EntregadorPage>(id));
                        });
                        
                    } else if(funcaoUsuario == "cliente"){
                       
                      telaBotoes -> clear();
                      telaBotoes -> show();
                      
                      telaBotoes -> addWidget(
                        make_unique<Wt::WText>("<h2>Painel do cliente</h2>")
                      );

                      auto botaoProdutos = telaBotoes -> addWidget(
                        make_unique<Wt::WPushButton>("Produtos")
                      );

                      auto botaoCarrinho = telaBotoes -> addWidget(
                        make_unique<Wt::WPushButton>("Meu Carrinho")
                      );

                      auto botaoCompras = telaBotoes -> addWidget(
                        make_unique<Wt::WPushButton>("Minhas compras")
                      );

                      auto botaoPerfil = telaBotoes -> addWidget(
                        make_unique<Wt::WPushButton>("Meus Dados")
                      );

                      botaoProdutos -> clicked().connect([conteudo, id = this -> idCliente](){
                            conteudo -> clear();
                            conteudo -> addWidget(make_unique<ClienteProdutoPage>(id));
                      });

                      
                      botaoCompras -> clicked().connect([conteudo, id = this -> idCliente](){

                            conteudo -> clear();
                            conteudo -> addWidget(
                                make_unique<MinhasComprasPage>(id)
                            );

                      });

                      
                      botaoCarrinho -> clicked().connect([conteudo, id = this -> idCliente](){
                            conteudo -> clear();
                            conteudo -> addWidget(make_unique<CarrinhoPage>(id));

                      });

                      
                      botaoPerfil -> clicked().connect([conteudo](){

                            conteudo -> clear();
                            conteudo -> addWidget(
                                make_unique<Wt::WText>("Meu Perfil")
                            );

                      });
                }}


                )
            );
            

        });
    }
};

int main(int argc, char** argv) {
    return Wt::WRun(argc, argv,
        [](const Wt::WEnvironment& env) {
  
            return make_unique<MinhaAplicacao>(env);
        }
    );
}

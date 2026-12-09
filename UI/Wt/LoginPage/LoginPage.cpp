#include "LoginPage.hpp"

#include <Wt/WText.h>
#include <Wt/WLabel.h>
#include <Wt/WLineEdit.h>
#include <Wt/WPushButton.h>
#include <Wt/WBreak.h>
#include <Wt/WPasswordEdit.h>


#include "../../../service/ServiceCliente/serviceCliente.hpp"

LoginPage::LoginPage(std::function<void(int, std::string)> aoLogar){

    addWidget(std::make_unique<Wt::WText>(
       "<h2>Faça seu Login</h2>" 
    ));

    addWidget(std::make_unique<Wt::WBreak>());
    
    addWidget(std::make_unique<Wt::WLabel>("Email: "));
    auto email = addWidget(std::make_unique<Wt::WLineEdit>());
    
    addWidget(std::make_unique<Wt::WBreak>());
    
    addWidget(std::make_unique<Wt::WLabel>("Senha: "));
    auto senha = addWidget(std::make_unique<Wt::WPasswordEdit>());

    addWidget(std::make_unique<Wt::WBreak>());
    addWidget(std::make_unique<Wt::WBreak>());
    
    auto botaoLogin = addWidget(
        std::make_unique<Wt::WPushButton>("Entrar")
    );
    
    addWidget(std::make_unique<Wt::WBreak>());

    auto mensagem = addWidget(std::make_unique<Wt::WText>(""));

    botaoLogin -> clicked().connect([=](){

    try {

        string emailCliente = email -> text().toUTF8();
        string senhaCliente = senha -> text().toUTF8();

       Cliente cliente = ServiceCliente::cliente_login(emailCliente, senhaCliente);
       
        email -> setText("");
        senha -> setText("");
       
        aoLogar(cliente.getId(), cliente.getFuncao());
    } catch(const exception& e){

        mensagem -> setText(
            string("Erro: ") + e.what()
        );

    }


    });


}

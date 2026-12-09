#include "CadastroPage.hpp"

#include <Wt/WText.h>
#include <Wt/WLabel.h>
#include <Wt/WLineEdit.h>
#include <Wt/WPushButton.h>
#include <Wt/WBreak.h>
#include <Wt/WPasswordEdit.h>

#include "../../../service/ServiceCliente/serviceCliente.hpp"

CadastroPage::CadastroPage(){

    addWidget(std::make_unique<Wt::WText>(
       "<h2>Criar Conta </h2>" 
    ));

    addWidget(std::make_unique<Wt::WBreak>());
    
    addWidget(std::make_unique<Wt::WLabel>("Nome: "));
    auto nome = addWidget(std::make_unique<Wt::WLineEdit>());
    
    addWidget(std::make_unique<Wt::WBreak>());
    
    addWidget(std::make_unique<Wt::WLabel>("Email: "));
    auto email = addWidget(std::make_unique<Wt::WLineEdit>());
    
    addWidget(std::make_unique<Wt::WBreak>());
    
    addWidget(std::make_unique<Wt::WLabel>("Telefone: "));
    auto telefone = addWidget(std::make_unique<Wt::WLineEdit>());
    
    addWidget(std::make_unique<Wt::WBreak>());
    
    addWidget(std::make_unique<Wt::WLabel>("Senha: "));
    auto senha = addWidget(std::make_unique<Wt::WPasswordEdit>());

    addWidget(std::make_unique<Wt::WBreak>());
    addWidget(std::make_unique<Wt::WBreak>());
    
    auto botaoCadastro = addWidget(
        std::make_unique<Wt::WPushButton>("Cadastrar")
    );
    
    addWidget(std::make_unique<Wt::WBreak>());

    auto mensagem = addWidget(std::make_unique<Wt::WText>(""));

    botaoCadastro -> clicked().connect([=](){


    try {

        string nomeCliente = nome -> text().toUTF8();
        string emailCliente = email -> text().toUTF8();
        string telefoneCliente = telefone -> text().toUTF8();
        string senhaCliente = senha -> text().toUTF8();

        int id = ServiceCliente::cliente_id();

        ServiceCliente::cliente_inserir(
        id, nomeCliente, 
        emailCliente, telefoneCliente, 
        senhaCliente, "cliente");

        nome -> setText("");
        email -> setText("");
        telefone -> setText("");
        senha -> setText("");

        mensagem -> setText("Cadastro realizado com sucesso!");

    } catch(const exception& e){

        mensagem -> setText(
            string("Erro: ") + e.what()
        );

    }


    });


}

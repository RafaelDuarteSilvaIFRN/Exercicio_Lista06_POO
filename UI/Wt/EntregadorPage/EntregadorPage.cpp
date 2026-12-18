#include "EntregadorPage.hpp"

#include <Wt/WText.h>
#include <Wt/WLabel.h>
#include <Wt/WLineEdit.h>
#include <Wt/WPushButton.h>
#include <Wt/WBreak.h>
#include <Wt/WComboBox.h>
#include <Wt/WPasswordEdit.h>
#include <Wt/WTable.h>

#include "../../../service/ServiceVenda/serviceVenda.hpp"
#include "../../../service/ServiceCliente/serviceCliente.hpp"

#include <ctime>
#include <iomanip>
#include <sstream>
#include <stdexcept>

EntregadorPage::EntregadorPage(int id){

    idEntregador = id;
    Cliente entregador = ServiceCliente::cliente_listar_id(idEntregador);

    addWidget(make_unique<Wt::WText>("<h2>Meus Dados</h2>"));
    addWidget(make_unique<Wt::WBreak>());
    
    addWidget(make_unique<Wt::WText>("Nome: " + entregador.getNome()));
    addWidget(make_unique<Wt::WBreak>());
    
    addWidget(make_unique<Wt::WText>("Email: " + entregador.getEmail()));
    addWidget(make_unique<Wt::WBreak>());

    addWidget(make_unique<Wt::WText>("Telefone: " + entregador.getFone()));
    addWidget(make_unique<Wt::WBreak>());

    addWidget(make_unique<Wt::WText>("Função: " + entregador.getFuncao()));
    addWidget(make_unique<Wt::WBreak>());

    addWidget(make_unique<Wt::WText>("<h2>Minhas entregas</h2>"));

    addWidget(make_unique<Wt::WBreak>());

    auto tabela = addWidget(make_unique<Wt::WTable>());

    tabela->setStyleClass("minhaTabela");
    tabela->setWidth(Wt::WLength("40%"));

    tabela -> elementAt(0,0) -> addWidget(make_unique<Wt::WText>("venda"));
    tabela -> elementAt(0,1) -> addWidget(make_unique<Wt::WText>("Cliente"));
    tabela -> elementAt(0,2) -> addWidget(make_unique<Wt::WText>("Data"));
    tabela -> elementAt(0,3) -> addWidget(make_unique<Wt::WText>("Total"));
    tabela -> elementAt(0,4) -> addWidget(make_unique<Wt::WText>("Status"));
    tabela -> elementAt(0,5) -> addWidget(make_unique<Wt::WText>("Ação"));

    int linha = 1;
    bool encontrou = false;

    for (const Venda& venda: ServiceVenda::venda_Listar()){

        if(venda.getIdEntregador() != idEntregador){
            continue;
        }

        encontrou = true;

        Cliente cliente = ServiceCliente::cliente_listar_id(venda.getIdCliente());

        ostringstream dataString;
        time_t tempo = chrono::system_clock::to_time_t(venda.getData());

        tm dataFormatada{};
        localtime_r(&tempo, &dataFormatada);
        dataString << put_time(&dataFormatada, "%d/%m/%Y %H:%M");

        ostringstream total;
        total << fixed << setprecision(2) << venda.getTotal();


        tabela -> elementAt(linha,0) -> addWidget(make_unique<Wt::WText>(to_string(venda.getId())));
        tabela -> elementAt(linha,1) -> addWidget(make_unique<Wt::WText>(cliente.getNome()));
        tabela -> elementAt(linha,2) -> addWidget(make_unique<Wt::WText>(dataString.str()));
        tabela -> elementAt(linha,3) -> addWidget(make_unique<Wt::WText>(total.str()));
        auto status = tabela -> elementAt(linha,4) -> addWidget(make_unique<Wt::WText>(venda.getEntregue() ? "entregue" : "pendente"));
        
        if(!venda.getEntregue()){
           auto botaoConfirmar = tabela -> elementAt(linha, 5) -> addWidget(
            make_unique<Wt::WPushButton>("Confirmar entrega"));

            int idVenda = venda.getId();

            botaoConfirmar -> clicked().connect(
                [idVenda, idEntregador = this -> idEntregador, status, botaoConfirmar](){

                try{

                    ServiceVenda::venda_confirmarEntrega(idVenda, idEntregador);

                    status -> setText("Entregue");
                    botaoConfirmar -> setDisabled(true);
 
                } catch(const exception& e){
                    status -> setText(
                        string("Error: ") + e.what()
                    );
                }

            });
        }

        linha++;
    }

    if(!encontrou){
        addWidget(make_unique<Wt::WText>("Nenhuma entrega foi atribuida a você"));
    }
}
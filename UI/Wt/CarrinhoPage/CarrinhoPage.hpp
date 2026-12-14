#ifndef CARRINHO_PAGE_HPP
#define CARRINHO_PAGE_HPP

#include <Wt/WContainerWidget.h>

class CarrinhoPage : public Wt::WContainerWidget {

    private:
        int idCliente;
        Wt::WContainerWidget* areaTabela;

        void atualizarTabela();
    public:
        CarrinhoPage(int id);

};

#endif
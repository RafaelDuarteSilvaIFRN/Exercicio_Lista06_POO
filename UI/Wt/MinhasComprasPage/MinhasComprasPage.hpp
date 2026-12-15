#ifndef MINHAS_COMPRAS_PAGE_HPP
#define MINHAS_COMPRAS_PAGE_HPP

#include <Wt/WContainerWidget.h>

class MinhasComprasPage : public Wt::WContainerWidget {

    private:
        int idCliente;
        Wt::WContainerWidget* areaTabela;
        Wt::WContainerWidget* areaDetalhes;

        void atualizarTabela();
        void mostrarDetalhes(int idVenda);
    public:
        MinhasComprasPage(int id);
        
};

#endif
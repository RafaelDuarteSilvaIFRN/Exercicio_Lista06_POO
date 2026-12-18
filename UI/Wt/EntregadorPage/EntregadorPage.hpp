#ifndef ENTREGADOR_PAGE_HPP
#define ENTREGADOR_PAGE_HPP

#include <Wt/WContainerWidget.h>

class EntregadorPage: public Wt::WContainerWidget {

    private:
        int idEntregador;

    public:
        EntregadorPage(int id);
    };

#endif
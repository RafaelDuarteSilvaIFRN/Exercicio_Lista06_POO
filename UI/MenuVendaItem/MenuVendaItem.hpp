#ifndef MENU_VENDAITEM_HPP
#define MENU_VENDAITEM_HPP

#include <iostream>
#include <string>

#include "../../service/ServiceVendaItem/serviceVendaItem.hpp"
using namespace std;

class MenuVendaItem{
    public: 
        void abrirArquivo();
        int menuVendaItemOpções();
        void vendaItem_Inserir();
        void vendaItem_Listar();
        void vendaItem_ListarId();
        void vendaItem_Atualizar();
        void vendaItem_Excluir();
};

#endif
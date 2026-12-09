#ifndef VENDAITEMDAO_HPP
#define VENDAITEMDAO_HPP

#include <vector>
#include "../VendaItem/VendaItem.hpp"
#include "../DAO/DAO.hpp"

class VendaItemDAO : public DAO<VendaItem>{
    
    public:

        void Abrir();

        void Salvar();
};

#endif
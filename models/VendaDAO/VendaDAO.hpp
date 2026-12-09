#ifndef VENDADAO_HPP
#define VENDADAO_HPP

#include <vector>
#include "../Venda/Venda.hpp"
#include "../DAO/DAO.hpp"

class VendaDAO : public DAO<Venda>{

    public:

        void Abrir() override;

        void Salvar() override;
};

#endif
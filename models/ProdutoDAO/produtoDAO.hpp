#ifndef PRODUTODAO_HPP
#define PRODUTODAO_HPP

#include <vector>
#include "../produto/produto.hpp"
#include "../DAO/DAO.hpp"

class ProdutoDAO : public DAO<Produto>{

    public:

        void Abrir() override;

        void Salvar() override;
};

#endif
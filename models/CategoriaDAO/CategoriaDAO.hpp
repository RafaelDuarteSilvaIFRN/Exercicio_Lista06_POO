#ifndef CATEGORIADAO_HPP
#define CATEGORIADAO_HPP

#include <vector>
#include "../Categoria/Categoria.hpp"
#include "../DAO/DAO.hpp"

class CategoriaDAO: public DAO<Categoria>{

    public:

        void Abrir() override;

        void Salvar() override;
};

#endif
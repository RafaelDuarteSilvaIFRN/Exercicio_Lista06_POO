#ifndef CLIENTEDAO_HPP
#define CLIENTEDAO_HPP

#include "../Cliente/Cliente.hpp"
#include "../DAO/DAO.hpp"

class ClienteDAO : public DAO<Cliente>{
    
    public:
        void Abrir() override;
        void Salvar() override;
    
};

#endif
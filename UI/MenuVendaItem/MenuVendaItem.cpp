#include "MenuVendaItem.hpp"
#include "../../models/Venda/Venda.hpp"
#include "../../models/Produto/produto.hpp"

#include "../../service/ServiceProduto/serviceProduto.hpp"
#include "../../service/ServiceVenda/serviceVenda.hpp"
#include <iomanip>
using namespace std;

int MenuVendaItem::menuVendaItemOpções(){

    cout << "\nMenu de itens de vendas\n";
    cout << "1 - Inserir item de vendas\n";
    cout << "2 - Listar item de vendas\n";
    cout << "3 - Buscar id de item de venda\n";
    cout << "4 - Atualizar item de venda\n";
    cout << "5 - Excluir id de item de venda\n";
    cout << "0 - Voltar para o menu principal\n";
    cout << "Escolha uma opcao: ";

    int opcao;
    cin >> opcao;

    return opcao;
}

void MenuVendaItem::vendaItem_Inserir(){
    int id, id_venda, id_produto, qtd;

    cout << "Digite o Id: ";
    cin >> id;
    cin.ignore();

    cout << "Digite o id da venda: ";
    cin >> id_venda;
    cin.ignore();

    cout << "\nDigite o id do produto: ";
    cin >> id_produto;
    cin.ignore();

    cout << "\nDigite a quantidade: ";
    cin >> qtd;
    cin.ignore();

    try{

        ServiceVendaItem::vendaItem_inserir(id, id_venda, id_produto, qtd);

        cout << "Item de venda cadastrado com sucesso!\n";
    } catch(const exception& e){
        cout << "Erro ao cadastrar item de venda: " << e.what() << endl;
    }
}

void MenuVendaItem::vendaItem_Listar(){
    try{
            vector<VendaItem> item_vendas = ServiceVendaItem::vendaItem_listar();
        
            if(item_vendas.empty()){
            cout << "Nenhum item de venda cadastrado!\n";
            return;
            }   
            
            for(const VendaItem& item: item_vendas){
                cout << item.ToString();

                try{
                    Produto p = ServiceProduto::produto_listar_id(item.getIdProduto());
                    cout << "Produto: " << p.getDescricao();

                } catch(const exception& e){
                    cout << "Produto: Não encontrado!\n";
                }
        }
    } catch(const exception& e){
        cout << "Erro ao listar itens de venda: " << e.what() << endl;
    }
}

void MenuVendaItem::vendaItem_ListarId(){

    int id;
    cout << "Informe o id do item de venda que deseja encontrar: ";
    cin >> id;

    try{
        VendaItem item = ServiceVendaItem::vendaItem_listar_id(id);
        
        cout << "\nItem de venda encontrado!\n";
        cout << item.ToString() << "\n";
    } catch(const exception& e) {
        cout << "Erro ao Buscar item de venda: " << e.what() << endl;
    }
}

void MenuVendaItem::vendaItem_Atualizar(){
     int id, id_venda, id_produto, qtd, escolher_item;

    cout << "informe o Id: ";
    cin >> id;
    cin.ignore();

    try{
        VendaItem item = ServiceVendaItem::vendaItem_listar_id(id);
        id_venda = item.getIdVenda();
        id_produto = item.getIdProduto();
        qtd = item.getQuantidade();

        cout << "Selecione qual item vc deseja atualizar:\n";
        cout << "[1] id da venda  [2] id do produto  [3] Quantidade\n";
        cin >> escolher_item;
        cin.ignore();

        switch(escolher_item){

            case 1 : {
                    cout << "\nInforme o novo valor de id da venda que vc deseja atualizar: ";
                    cin >> id_venda;
                    cin.ignore();
                    break;
            }

            case 2: {
                cout << "Informe o novo valor de id do produto que vc deseja atualizar: ";
                cin >> id_produto;
                cin.ignore();
                break;
            }

            case 3: {
                cout << "\nInforme a nova quantidade que vc deseja atualizar: ";
                cin >> qtd;
                cin.ignore();
                break;
            }

            default :{
                cout << "Opção invalida!\n";
                return;
            }

        }
        
        ServiceVendaItem::vendaItem_atualizar(id, id_venda, id_produto, qtd);

        cout << "\nItem de venda atualizado com sucesso!\n";
    } catch(const exception& e){
        cout << "Erro ao atualizar item de venda: " << e.what() << endl;
    }
}


void MenuVendaItem::vendaItem_Excluir(){
    int id;
    cout << "Digite o Id que deseja excluir: ";
    cin >> id;
    cin.ignore();
    
    try{
        ServiceVendaItem::vendaItem_excluir(id);
        cout << "item de Venda excluido com sucesso!\n";
    } catch(const exception& e){
        cout << "Erro ao excluir item de venda: " << e.what() << endl;
    }   
}
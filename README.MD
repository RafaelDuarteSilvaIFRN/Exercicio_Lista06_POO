# Sistema de Comercio Eletrônico! (ainda em produção).

## Instalação do wsl usando o Debian.

> wsl --install -d Debian

> sudo apt update

> sudo apt upgrade

## Para compilar o projeto no terminal(apenas para testes, não precisa executar).

> g++ -Wall Lista06_Exercicio.cpp models/Cliente/Cliente.cpp models/ClienteDAO/ClienteDao.cpp models/Venda/Venda.cpp models/VendaDAO/VendaDAO.cpp  UI/UI.cpp UI/MenuCliente/MenuCliente.cpp UI/MenuVenda/MenuVenda.cpp models/Categoria/Categoria.cpp models/CategoriaDAO/CategoriaDAO.cpp UI/MenuCategoria/MenuCategoria.cpp models/Produto/produto.cpp models/ProdutoDAO/produtoDAO.cpp UI/MenuProduto/menuProduto.cpp models/VendaItem/vendaItem.cpp models/VendaItemDAO/vendaItemDAO.cpp UI/MenuVendaItem/MenuVendaItem.cpp service/ServiceCategoria/serviceCategoria.cpp service/ServiceCliente/serviceCliente.cpp service/ServiceVenda/serviceVenda.cpp service/ServiceProduto/serviceProduto.cpp  -o  lista06

# Antes de executar os componentes abaixo no terminal, verifique se esta dentro do terminal Debian ou wsl.

## Instalação do compilador C++ (instala o G++, GCC e algumas ferramentas que ajudam na compilação do C++.).

> sudo apt install build-essential

## Instalação do CMake.

> sudo apt install cmake

## Instalação do Nlohmann/json.

> sudo apt install nlohmann-json3-dev

## Instalação das depedências do Wt.

> sudo apt install pkg-config libssl-dev libboost-all-dev

## Instalação do Wt.

> Acesse o link "https://www.webtoolkit.eu/wt/download"
> baixe o arquivo "Source (.tar.gz)"  Wt 4.15.0
> Provavelmente virá compactado, é só extrair

# Importante, a instalação dos itens abaixo deve ser feito dentro da pasta baixada e extraida do wt, onde está o arquivo CMakeLists.txt da biblioteca.

## Abra o terminal integrado do VS Code, selecione o perfil Debian (WSL) e navegue até a pasta wt-4.15.0, onde está localizado o arquivo CMakeLists.txt da biblioteca. Em seguida, execute os três comandos abaixo.

> cmake -S . -B build

> cmake --build build

> sudo cmake --install build

# Antes de compilar e executar os comandos abaixo, verifique se você esta na pasta principal do projeto (ExercicioListaPOO06).

## Para configurar e compilar o projeto.

> cmake -S . -B build

> cmake --build build

## para executar o projeto.

> ./build/ComercioWeb --http-address 0.0.0.0 --http-port 8080 --docroot resources

## Acesse o "http://localhost:8080".

### para encerrar o programa, é só dar ctrl + c

### Observação: A instalação do Wt e de suas dependências é realizada apenas uma vez por ambiente Debian. Portanto, não será necessário instalar tudo novamente nas próximas atualizações do projeto. Basta atualizar os arquivos e executar novamente o comando de compilação quando houver alterações no código.
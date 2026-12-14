#ifndef IDESCONTO_H
#define IDESCONTO_H

// Interface: capacidade de aplicar desconto
class IDesconto {
public:
    virtual ~IDesconto() {}
    virtual void aplicarDesconto() = 0;
};

#endif

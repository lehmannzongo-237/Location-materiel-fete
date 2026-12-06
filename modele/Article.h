#pragma once
#include <string>

enum class TypeArticle { Unite, Lot, Consommable };

class Article {
public:
    Article(const std::string& nom, int stock) : m_nom(nom), m_stock(stock) {}
    virtual ~Article() {}
    virtual TypeArticle type() const = 0;

    const std::string& nom() const { return m_nom; }
    int stockTotal() const { return m_stock; }
    void retirerDuStock(int q) { m_stock -= q; }

private:
    std::string m_nom;
    int m_stock;
};
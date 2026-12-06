#pragma once
#include "Article.h"

class ArticleLot : public Article {
public:
    ArticleLot(const std::string& nom, int nbLots, int piecesParLot)
        : Article(nom, nbLots), m_piecesParLot(piecesParLot) {}
    TypeArticle type() const override { return TypeArticle::Lot; }
    int piecesParLot() const { return m_piecesParLot; }

private:
    int m_piecesParLot;
};
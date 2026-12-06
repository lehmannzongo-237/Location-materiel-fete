#pragma once
#include "Article.h"

class ArticleConsommable : public Article {
public:
    ArticleConsommable(const std::string& nom, int stock) : Article(nom, stock) {}
    TypeArticle type() const override { return TypeArticle::Consommable; }
};
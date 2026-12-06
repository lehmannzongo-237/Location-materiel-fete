#pragma once
#include "Article.h"

class ArticleUnite : public Article {
public:
    ArticleUnite(const std::string& nom, int stock) : Article(nom, stock) {}
    TypeArticle type() const override { return TypeArticle::Unite; }
};
#pragma once
#include "Article.h"
#include "Reservation.h"
#include <vector>

struct ResultatReservation {
    int id;      
    int accordee;   
    int manquant;   
};

class Planning {
public:
    Planning() : m_prochainId(1) {}
    ~Planning();
    Planning(const Planning&) = delete;
    Planning& operator=(const Planning&) = delete;

    Article* ajouterArticle(Article* a);   

    int disponible(const Article* a, int debut, int fin) const;
    int occupation(const Article* a, int jour) const;

    ResultatReservation reserver(Article* a, int quantite, int debut, int fin, int caution = 0);
    bool annuler(int idReservation);
    int retourner(int idReservation, int retenue); 
    bool vendre(Article* a, int quantite);          

    int nombreReservations() const { return (int)m_reservations.size(); }
    int nombreArticles() const { return (int)m_articles.size(); }
const Article* article(int index) const {
        if (index < 0 || index >= (int)m_articles.size()) return nullptr;
        return m_articles[index];
    }
std::vector<int> occupationDuMois(const Article* a, int premierJour, int nbJours) const {
        std::vector<int> resultat;
        for (int j = 0; j < nbJours; ++j)
            resultat.push_back(occupation(a, premierJour + j));
        return resultat;
    }

private:
    std::vector<Article*> m_articles;
    std::vector<Reservation*> m_reservations;
    int m_prochainId;
};

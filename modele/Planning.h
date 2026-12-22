#pragma once
#include "Article.h"
#include "Reservation.h"
#include "Retour.h"
#include <vector>

struct ResultatReservation {
    int id;
    int accordee;
    int manquant;
};
truct Demande {
    Article* article;
    int quantite;
};

struct Manque {
    std::string article;
    int quantite;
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
    std::vector<int> occupationDuMois(const Article* a, int premierJour, int nbJours) const;

    ResultatReservation reserver(Article* a, int quantite, int debut, int fin, int caution = 0);
    bool annuler(int idReservation);
    int retourner(int idReservation, int retenue);
        ResultatRetour enregistrerRetour(int idReservation, int jourRetour, int casse, int penaliteParJour);
    bool vendre(Article* a, int quantite);
std::vector<Manque> reserverCommande(const std::vector<Demande>& demandes, int debut, int fin);

    int nombreReservations() const { return (int)m_reservations.size(); }
    int nombreArticles() const { return (int)m_articles.size(); }

    const std::vector<Article*>& articles() const { return m_articles; }
    const std::vector<Reservation*>& reservations() const { return m_reservations; }

    const Article* article(int index) const {
        if (index < 0 || index >= (int)m_articles.size()) return nullptr;
        return m_articles[index];
    }

private:
    std::vector<Article*> m_articles;
    std::vector<Reservation*> m_reservations;
    int m_prochainId;
};


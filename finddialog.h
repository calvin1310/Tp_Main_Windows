#ifndef FINDDIALOG_H
#define FINDDIALOG_H

#include <QDialog>
#include <QRegularExpression>

class QCheckBox;
class QLabel;
class QLineEdit;
class QPushButton;

class FindDialog : public QDialog
{
    Q_OBJECT

public:
    FindDialog(QWidget *parent = nullptr);

signals:
    void rechercherSuivant(const QString &texte, Qt::CaseSensitivity cs);
    void rechercherPrecedent(const QString &texte, Qt::CaseSensitivity cs);
    void rechercherSuivant(const QRegularExpression &re, Qt::CaseSensitivity cs);
    void rechercherPrecedent(const QRegularExpression &re, Qt::CaseSensitivity cs);

private slots:
    void validerBouton(const QString &texte);
    void clicRechercher();

private:
    QLabel *label;
    QLineEdit *texteRecherche;
    QCheckBox *respecterCasse;
    QCheckBox *rechercheArriere;
    QCheckBox *rechercheRegExp;
    QPushButton *boutonRechercher;
    QPushButton *boutonFermer;
};

#endif
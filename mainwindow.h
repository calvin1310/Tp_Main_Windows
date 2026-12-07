#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QRegularExpression>

class QTextEdit;
class FindDialog;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);

public slots:
    void nouveau();
    void ouvrir();
    void aPropos();
    void rechercher();
    void rechercherSuivant(const QString &texte, Qt::CaseSensitivity cs);
    void rechercherPrecedent(const QString &texte, Qt::CaseSensitivity cs);
    void rechercherSuivant(const QRegularExpression &re, Qt::CaseSensitivity cs);
    void rechercherPrecedent(const QRegularExpression &re, Qt::CaseSensitivity cs);

private:
    void setupEditor();
    void setupFileMenu();
    void setupEditMenu();
    void setupHelpMenu();
    void setupFind();
    void finRecherche(bool arriere);

    QTextEdit *editor;
    FindDialog *findDialog;
};

#endif
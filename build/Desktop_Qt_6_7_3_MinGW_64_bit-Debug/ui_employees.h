/********************************************************************************
** Form generated from reading UI file 'employees.ui'
**
** Created by: Qt User Interface Compiler version 6.7.3
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_EMPLOYEES_H
#define UI_EMPLOYEES_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QDateEdit>
#include <QtWidgets/QDateTimeEdit>
#include <QtWidgets/QDoubleSpinBox>
#include <QtWidgets/QFrame>
#include <QtWidgets/QGraphicsView>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QListWidget>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QProgressBar>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QSpinBox>
#include <QtWidgets/QStackedWidget>
#include <QtWidgets/QTableWidget>
#include <QtWidgets/QTextEdit>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_employees
{
public:
    QWidget *centralwidget;
    QVBoxLayout *verticalLayout;
    QStackedWidget *stackedWidget;
    QWidget *page_login;
    QVBoxLayout *verticalLayout_login;
    QFrame *frame_login;
    QVBoxLayout *verticalLayout_2;
    QSpacerItem *verticalSpacer_top_login;
    QHBoxLayout *horizontalLayout_login;
    QSpacerItem *horizontalSpacer_left_login;
    QFrame *frame_login_card;
    QVBoxLayout *verticalLayout_3;
    QLabel *label_login_title;
    QLabel *label_login_subtitle;
    QSpacerItem *verticalSpacer_2;
    QLabel *label_cin_login;
    QLineEdit *lineEdit_cin_login;
    QLabel *label_password_login;
    QLineEdit *lineEdit_password_login;
    QPushButton *pushButton_mot_de_passe_oublie;
    QSpacerItem *verticalSpacer_3;
    QPushButton *pushButton_connexion;
    QPushButton *pushButton_empreinte;
    QLabel *label_captcha_title;
    QHBoxLayout *horizontalLayout_captcha;
    QLabel *label_captcha_image;
    QPushButton *pushButton_refresh_captcha;
    QLineEdit *lineEdit_captcha_input;
    QFrame *frame_separator_login;
    QPushButton *pushButton_creer_compte;
    QSpacerItem *horizontalSpacer_right_login;
    QSpacerItem *verticalSpacer_bottom_login;
    QWidget *page_create_account;
    QVBoxLayout *verticalLayout_create;
    QFrame *frame_create_bg;
    QVBoxLayout *vl_create_outer;
    QSpacerItem *vSpacer_top_create;
    QHBoxLayout *hl_create_center;
    QSpacerItem *hSpacer_left_create;
    QFrame *frame_create_card;
    QVBoxLayout *vl_create_card;
    QLabel *label_create_title;
    QLabel *label_create_subtitle;
    QFrame *frame_sep_create_top;
    QLabel *label_cin_create;
    QLineEdit *lineEdit_cin_create;
    QLabel *label_role_create;
    QComboBox *comboBox_role_create;
    QLabel *label_password_create;
    QLineEdit *lineEdit_password_create;
    QLabel *label_confirm_password_create;
    QLineEdit *lineEdit_confirm_password_create;
    QFrame *frame_sep_create_mid;
    QLabel *label_security_hint_create;
    QLabel *label_q1_create;
    QLineEdit *lineEdit_reponse1_create;
    QLabel *label_q2_create;
    QLineEdit *lineEdit_reponse2_create;
    QLabel *label_q3_create;
    QLineEdit *lineEdit_reponse3_create;
    QSpacerItem *vSpacer_create_mid;
    QPushButton *pushButton_save_account;
    QPushButton *pushButton_retour_login_create;
    QSpacerItem *hSpacer_right_create;
    QSpacerItem *vSpacer_bot_create;
    QWidget *page_password_recovery;
    QVBoxLayout *verticalLayout_recovery;
    QFrame *frame_recovery;
    QVBoxLayout *verticalLayout_4;
    QSpacerItem *verticalSpacer_top_recovery;
    QHBoxLayout *horizontalLayout_recovery;
    QSpacerItem *horizontalSpacer_left_recovery;
    QFrame *frame_recovery_card;
    QVBoxLayout *verticalLayout_5;
    QLabel *label_recovery_title;
    QLabel *label_recovery_subtitle;
    QSpacerItem *verticalSpacer_4;
    QLabel *label_cin_recovery;
    QLineEdit *lineEdit_cin_recovery;
    QLabel *label_question1;
    QLineEdit *lineEdit_reponse1;
    QLabel *label_question2;
    QLineEdit *lineEdit_reponse2;
    QLabel *label_question3;
    QLineEdit *lineEdit_reponse3;
    QSpacerItem *verticalSpacer_5;
    QPushButton *pushButton_verifier_reponses;
    QPushButton *pushButton_retour_login;
    QSpacerItem *horizontalSpacer_right_recovery;
    QSpacerItem *verticalSpacer_bottom_recovery;
    QWidget *page_main;
    QVBoxLayout *verticalLayout_main;
    QFrame *headerFrame;
    QHBoxLayout *headerLayout;
    QLabel *label_logo;
    QVBoxLayout *titleLayout;
    QLabel *label_title;
    QLabel *label_subtitle;
    QSpacerItem *headerSpacer;
    QVBoxLayout *userInfoLayout;
    QLabel *label_user_info;
    QLabel *label_date_info;
    QPushButton *pushButton_deconnexion;
    QFrame *navFrame;
    QHBoxLayout *navLayout;
    QPushButton *pushButton_nav_bateaux;
    QPushButton *pushButton_nav_pecheurs;
    QPushButton *pushButton_nav_factures;
    QPushButton *pushButton_nav_captures;
    QPushButton *pushButton_nav_employes;
    QPushButton *pushButton_nav_parkings;
    QSpacerItem *navSpacer;
    QHBoxLayout *mainContentLayout;
    QFrame *leftPanel;
    QVBoxLayout *leftPanelLayout;
    QGroupBox *groupBox_ajout;
    QVBoxLayout *ajoutLayout;
    QVBoxLayout *formLayout_ajout;
    QLabel *label_nom_complet_ajout;
    QLineEdit *lineEdit_nom_complet_ajout;
    QLabel *label_date_naissance_ajout;
    QDateEdit *dateEdit_date_naissance_ajout;
    QLabel *label_cin_ajout;
    QLineEdit *lineEdit_cin_ajout;
    QLabel *label_poste_ajout;
    QComboBox *comboBox_poste_ajout;
    QLabel *label_statut_ajout;
    QComboBox *comboBox_statut_ajout;
    QLabel *label_telephone_ajout;
    QLineEdit *lineEdit_telephone_ajout;
    QLabel *label_adresse_ajout;
    QLineEdit *lineEdit_adresse_ajout;
    QLabel *label_salaire_ajout;
    QDoubleSpinBox *doubleSpinBox_salaire_ajout;
    QSpacerItem *verticalSpacer_ajout;
    QPushButton *pushButton_ajouter;
    QPushButton *pushButton_modifier;
    QPushButton *pushButton_supprimer;
    QPushButton *pushButton_annuler;
    QFrame *centerPanel;
    QVBoxLayout *centerPanelLayout;
    QFrame *searchFrame;
    QHBoxLayout *searchLayout;
    QLineEdit *lineEdit_recherche;
    QComboBox *comboBox_tri;
    QPushButton *pushButton_reset_filtres;
    QGroupBox *groupBox_liste;
    QVBoxLayout *listeLayout;
    QTableWidget *tableWidget_employes;
    QFrame *statsFrame;
    QHBoxLayout *statsLayout;
    QFrame *statCard1;
    QVBoxLayout *statCard1Layout;
    QLabel *label_total_count;
    QLabel *label_total_text;
    QFrame *statCard2;
    QVBoxLayout *statCard2Layout;
    QLabel *label_actifs_count;
    QLabel *label_actifs_text;
    QFrame *statCard3;
    QVBoxLayout *statCard3Layout;
    QLabel *label_conge_count;
    QLabel *label_conge_text;
    QFrame *statCard4;
    QVBoxLayout *statCard4Layout;
    QLabel *label_suspendus_count;
    QLabel *label_suspendus_text;
    QSpacerItem *horizontalSpacer_stats;
    QPushButton *pushButton_exporter;
    QPushButton *pushButton_statistiques;
    QWidget *page_bateaux;
    QVBoxLayout *verticalLayout_main_b;
    QFrame *headerFrame_b;
    QHBoxLayout *headerLayout_b;
    QLabel *label_logo_b;
    QVBoxLayout *titleLayout_b;
    QLabel *label_title_b;
    QLabel *label_subtitle_b;
    QSpacerItem *headerSpacer_b;
    QPushButton *pushButton_fullscreen;
    QVBoxLayout *userInfoLayout_b;
    QLabel *label_user_info_b;
    QLabel *label_date_info_b;
    QFrame *navFrame_b;
    QHBoxLayout *navLayout_b;
    QPushButton *pushButton_nav_bateaux_b;
    QPushButton *pushButton_nav_pecheurs_b;
    QPushButton *pushButton_nav_factures_b;
    QPushButton *pushButton_nav_captures_b;
    QPushButton *pushButton_nav_employes_b;
    QPushButton *pushButton_nav_parkings_b;
    QSpacerItem *navSpacer_b;
    QHBoxLayout *mainContentLayout_b;
    QFrame *leftPanel_b;
    QVBoxLayout *leftPanelLayout_b;
    QGroupBox *groupBox_ajout_b;
    QVBoxLayout *ajoutLayout_b;
    QLabel *label_nom_ajout;
    QLineEdit *lineEdit_nom_ajout;
    QLabel *label_type_ajout;
    QComboBox *comboBox_type_ajout;
    QLabel *label_capacite_ajout;
    QLineEdit *lineEdit_capacite_ajout;
    QLabel *label_poids_ajout;
    QLineEdit *lineEdit_poids_ajout;
    QLabel *label_temperature_moteur;
    QDoubleSpinBox *doubleSpinBox_temperature_moteur;
    QLabel *label_pression_huile;
    QDoubleSpinBox *doubleSpinBox_pression_huile;
    QLabel *label_date_ajout;
    QDateTimeEdit *dateEdit_acquisition_ajout;
    QLabel *label_statut_ajout_b;
    QComboBox *comboBox_statut_ajout_b;
    QSpacerItem *verticalSpacer_ajout_b;
    QPushButton *pushButton_ajouter_b;
    QPushButton *pushButton_annuler_b;
    QPushButton *pushButton_supprimer_b;
    QFrame *centerPanel_b;
    QVBoxLayout *centerPanelLayout_b;
    QFrame *searchFrame_b;
    QHBoxLayout *searchLayout_b;
    QLineEdit *lineEdit_recherche_b;
    QComboBox *comboBox_tri_b;
    QPushButton *pushButton_reset_filtres_b;
    QGroupBox *groupBox_liste_b;
    QVBoxLayout *listeLayout_b;
    QTableWidget *tableWidget_bateaux;
    QStackedWidget *stackedWidgetMetiers;
    QWidget *pageChecklist;
    QVBoxLayout *verticalLayout_checklist;
    QLabel *labelChecklistTitre;
    QListWidget *listWidgetChecklist;
    QHBoxLayout *horizontalLayout_checklist_btns;
    QPushButton *btnChecklistToutCocher;
    QSpacerItem *horizontalSpacer_buttons;
    QPushButton *btnChecklistRetour;
    QSpacerItem *verticalSpacer_large;
    QWidget *pagePrediction;
    QHBoxLayout *horizontalLayout_prediction;
    QGroupBox *groupBoxFacteurs;
    QVBoxLayout *verticalLayout_facteurs;
    QTextEdit *textEditFacteurs;
    QVBoxLayout *verticalLayout_right;
    QLabel *labelPredictionTitre;
    QProgressBar *progressBarRisque;
    QGraphicsView *graphicsViewPrediction;
    QPushButton *btnPredictionRetour;
    QFrame *statsFrame_b;
    QHBoxLayout *statsLayout_b;
    QFrame *statCard1_b;
    QVBoxLayout *statCard1Layout_b;
    QLabel *label_total_count_b;
    QLabel *label_total_text_b;
    QFrame *statCard2_b;
    QVBoxLayout *statCard2Layout_b;
    QLabel *label_actifs_count_b;
    QLabel *label_actifs_text_b;
    QFrame *statCard3_b;
    QVBoxLayout *statCard3Layout_b;
    QLabel *label_enmer_count;
    QLabel *label_enmer_text;
    QFrame *statCard4_b;
    QVBoxLayout *statCard4Layout_b;
    QLabel *label_maintenance_count;
    QLabel *label_maintenance_text;
    QSpacerItem *horizontalSpacer_stats_b;
    QPushButton *pushButton_exporter_b;
    QPushButton *pushButton_statistiques_b;
    QWidget *page_pecheurs;
    QVBoxLayout *verticalLayout_main_p;
    QFrame *headerFrame_p;
    QHBoxLayout *headerLayout_p;
    QLabel *label_logo_p;
    QVBoxLayout *titleLayout_p;
    QLabel *label_title_p;
    QLabel *label_subtitle_p;
    QSpacerItem *headerSpacer_p;
    QPushButton *pushButton_weather_alert_p;
    QPushButton *pushButton_enroll_face_p;
    QPushButton *pushButton_face_auth_p;
    QPushButton *pushButton_arduino_scenario_p;
    QPushButton *pushButton_fullscreen_p;
    QVBoxLayout *userInfoLayout_p;
    QLabel *label_user_info_p;
    QLabel *label_date_info_p;
    QFrame *navFrame_p;
    QHBoxLayout *navLayout_p;
    QPushButton *pushButton_nav_bateaux_p;
    QPushButton *pushButton_nav_pecheurs_p;
    QPushButton *pushButton_nav_factures_p;
    QPushButton *pushButton_nav_captures_p;
    QPushButton *pushButton_nav_employes_p;
    QPushButton *pushButton_nav_parkings_p;
    QSpacerItem *navSpacer_p;
    QHBoxLayout *mainContentLayout_p;
    QFrame *leftPanel_p;
    QVBoxLayout *leftPanelLayout_p;
    QGroupBox *groupBox_ajout_p;
    QVBoxLayout *ajoutLayout_p;
    QLabel *label_nom_ajout_p;
    QLineEdit *lineEdit_nom_ajout_p;
    QLabel *label_prenom_ajout_p;
    QLineEdit *lineEdit_prenom_ajout_p;
    QLabel *label_cin_ajout_p;
    QLineEdit *lineEdit_cin_ajout_p;
    QLabel *label_telephone_ajout_p;
    QLineEdit *lineEdit_telephone_ajout_p;
    QLabel *label_licence_ajout_p;
    QLineEdit *lineEdit_licence_ajout_p;
    QLabel *label_expiration_ajout_p;
    QDateEdit *dateEdit_expiration_ajout_p;
    QLabel *label_statut_ajout_p;
    QComboBox *comboBox_statut_ajout_p;
    QSpacerItem *verticalSpacer_ajout_p;
    QPushButton *pushButton_ajouter_p;
    QPushButton *pushButton_renouveler_p;
    QPushButton *pushButton_supprimer_p;
    QPushButton *pushButton_modifier_p;
    QFrame *centerPanel_p;
    QVBoxLayout *centerPanelLayout_p;
    QFrame *searchFrame_p;
    QHBoxLayout *searchLayout_p;
    QLineEdit *lineEdit_recherche_p;
    QComboBox *comboBox_tri_p;
    QPushButton *pushButton_reset_filtres_p;
    QGroupBox *groupBox_liste_p;
    QVBoxLayout *listeLayout_p;
    QTableWidget *tableWidget_pecheurs;
    QFrame *statsFrame_p;
    QHBoxLayout *statsLayout_p;
    QFrame *statCard1_p;
    QVBoxLayout *statCard1Layout_p;
    QLabel *label_total_count_p;
    QLabel *label_total_text_p;
    QFrame *statCard2_p;
    QVBoxLayout *statCard2Layout_p;
    QLabel *label_actifs_count_p;
    QLabel *label_actifs_text_p;
    QFrame *statCard3_p;
    QVBoxLayout *statCard3Layout_p;
    QLabel *label_expire_count_p;
    QLabel *label_expire_text_p;
    QFrame *statCard4_p;
    QVBoxLayout *statCard4Layout_p;
    QLabel *label_expired_count_p;
    QLabel *label_expired_text_p;
    QSpacerItem *horizontalSpacer_stats_p;
    QPushButton *pushButton_exporter_p;
    QPushButton *pushButton_statistiques_p;
    QWidget *page_quais;
    QVBoxLayout *verticalLayout_main_q;
    QFrame *headerFrame_q;
    QHBoxLayout *headerLayout_q;
    QLabel *label_logo_q;
    QVBoxLayout *titleLayout_q;
    QLabel *label_title_q;
    QLabel *label_subtitle_q;
    QSpacerItem *headerSpacer_q;
    QPushButton *pushButton_fullscreen_q;
    QVBoxLayout *userInfoLayout_q;
    QLabel *label_user_info_q;
    QLabel *label_date_info_q;
    QFrame *navFrame_q;
    QHBoxLayout *navLayout_q;
    QPushButton *pushButton_nav_bateaux_q;
    QPushButton *pushButton_nav_pecheurs_q;
    QPushButton *pushButton_nav_factures_q;
    QPushButton *pushButton_nav_captures_q;
    QPushButton *pushButton_nav_employes_q;
    QPushButton *pushButton_nav_parkings_q;
    QSpacerItem *navSpacer_q;
    QHBoxLayout *mainContentLayout_q;
    QFrame *leftPanel_q;
    QVBoxLayout *leftPanelLayout_q;
    QGroupBox *groupBox_ajout_q;
    QVBoxLayout *ajoutLayout_q;
    QLabel *label_numero;
    QLineEdit *lineEdit_numero;
    QLabel *label_capacite;
    QSpinBox *spinBox_capacite;
    QLabel *label_zone;
    QLineEdit *lineEdit_zone;
    QLabel *label_statut;
    QComboBox *comboBox_statut;
    QSpacerItem *verticalSpacer_ajout_q;
    QPushButton *pushButton_ajouter_q;
    QPushButton *pushButton_modifier_q;
    QPushButton *pushButton_supprimer_q;
    QPushButton *pushButton_annuler_q;
    QFrame *centerPanel_q;
    QVBoxLayout *centerPanelLayout_q;
    QFrame *searchFrame_q;
    QHBoxLayout *searchLayout_q;
    QLineEdit *lineEdit_recherche_q;
    QComboBox *comboBox_tri_q;
    QPushButton *pushButton_rafraichir;
    QGroupBox *groupBox_liste_q;
    QVBoxLayout *listeLayout_q;
    QTableWidget *tableWidget_quais;
    QFrame *statsFrame_q;
    QHBoxLayout *statsLayout_q;
    QFrame *statCard1_q;
    QVBoxLayout *statCard1Layout_q;
    QLabel *label_stat1_value;
    QLabel *label_stat1_label;
    QFrame *statCard2_q;
    QVBoxLayout *statCard2Layout_q;
    QLabel *label_stat2_value;
    QLabel *label_stat2_label;
    QFrame *statCard3_q;
    QVBoxLayout *statCard3Layout_q;
    QLabel *label_stat3_value;
    QLabel *label_stat3_label;
    QFrame *statCard4_q;
    QVBoxLayout *statCard4Layout_q;
    QLabel *label_stat4_value;
    QLabel *label_stat4_label;
    QSpacerItem *horizontalSpacer_stats_q;
    QPushButton *pushButton_export;
    QPushButton *pushButton_tri_capacite;
    QWidget *page_produits;
    QVBoxLayout *verticalLayout_produits_page;
    QVBoxLayout *verticalLayout_main_pr;
    QFrame *headerFrame_pr;
    QHBoxLayout *headerLayout_pr;
    QLabel *label_logo_pr;
    QVBoxLayout *titleLayout_pr;
    QLabel *label_title_pr;
    QLabel *label_subtitle_pr;
    QSpacerItem *headerSpacer_pr;
    QPushButton *pushButton_fullscreen_pr;
    QVBoxLayout *userInfoLayout_pr;
    QLabel *label_user_info_pr;
    QLabel *label_date_info_pr;
    QFrame *navFrame_pr;
    QHBoxLayout *navLayout_pr;
    QPushButton *pushButton_nav_bateaux_pr;
    QPushButton *pushButton_nav_pecheurs_pr;
    QPushButton *pushButton_nav_factures_pr;
    QPushButton *pushButton_nav_captures_pr;
    QPushButton *pushButton_nav_employes_pr;
    QPushButton *pushButton_nav_parkings_pr;
    QSpacerItem *navSpacer_pr;
    QHBoxLayout *mainContentLayout_pr;
    QFrame *leftPanel_pr;
    QVBoxLayout *leftPanelLayout_pr;
    QGroupBox *groupBox_produit_pr;
    QVBoxLayout *ajoutLayout_pr;
    QLabel *label_nom_produit_pr;
    QLineEdit *lineEdit_nom_produit_pr;
    QLabel *label_categorie_pr;
    QComboBox *comboBox_categorie_pr;
    QLabel *label_prix_unitaire_pr;
    QDoubleSpinBox *doubleSpinBox_prix_unitaire_pr;
    QLabel *label_stock_pr;
    QDoubleSpinBox *doubleSpinBox_stock_pr;
    QLabel *label_origine_pr;
    QLineEdit *lineEdit_origine_pr;
    QLabel *label_statut_pr;
    QComboBox *comboBox_statut_pr;
    QSpacerItem *verticalSpacer_ajout_pr;
    QPushButton *pushButton_ajouter_pr;
    QPushButton *pushButton_modifier_pr;
    QPushButton *pushButton_supprimer_pr;
    QPushButton *pushButton_annuler_pr;
    QFrame *centerPanel_pr;
    QVBoxLayout *centerPanelLayout_pr;
    QFrame *searchFrame_pr;
    QHBoxLayout *searchLayout_pr;
    QLineEdit *lineEdit_recherche_pr;
    QComboBox *comboBox_tri_pr;
    QPushButton *pushButton_reset_filtres_pr;
    QGroupBox *groupBox_liste_pr;
    QVBoxLayout *listeLayout_pr;
    QTableWidget *tableWidget_produits_pr;
    QFrame *statsFrame_pr;
    QHBoxLayout *statsLayout_pr;
    QFrame *statCard1_pr;
    QVBoxLayout *statCard1Layout_pr;
    QLabel *label_total_count_pr;
    QLabel *label_total_text_pr;
    QFrame *statCard2_pr;
    QVBoxLayout *statCard2Layout_pr;
    QLabel *label_disponible_count_pr;
    QLabel *label_disponible_text_pr;
    QFrame *statCard3_pr;
    QVBoxLayout *statCard3Layout_pr;
    QLabel *label_attente_count_pr;
    QLabel *label_attente_text_pr;
    QFrame *statCard4_pr;
    QVBoxLayout *statCard4Layout_pr;
    QLabel *label_epuise_count_pr;
    QLabel *label_epuise_text_pr;
    QSpacerItem *horizontalSpacer_stats_pr;
    QPushButton *pushButton_exporter_pr;
    QPushButton *pushButton_statistiques_pr;
    QPushButton *pushButton_classement_pr;
    QPushButton *pushButton_archivage_pr;
    QPushButton *pushButton_voir_archive_pr;
    QPushButton *pushButton_prediction_ia_pr;
    QWidget *page_finances;
    QVBoxLayout *verticalLayout_main_f;
    QFrame *headerFrame_f;
    QHBoxLayout *headerLayout_f;
    QLabel *label_logo_f;
    QVBoxLayout *titleLayout_f;
    QLabel *label_title_f;
    QLabel *label_subtitle_f;
    QSpacerItem *headerSpacer_f;
    QPushButton *pushButton_fullscreen_f;
    QVBoxLayout *userInfoLayout_f;
    QLabel *label_user_info_f;
    QLabel *label_date_info_f;
    QFrame *navFrame_f;
    QHBoxLayout *navLayout_f;
    QPushButton *pushButton_nav_bateaux_f;
    QPushButton *pushButton_nav_pecheurs_f;
    QPushButton *pushButton_nav_factures_f;
    QPushButton *pushButton_nav_captures_f;
    QPushButton *pushButton_nav_employes_f;
    QPushButton *pushButton_nav_parkings_f;
    QSpacerItem *navSpacer_f;
    QHBoxLayout *mainContentLayout_f;
    QFrame *leftPanel_f;
    QVBoxLayout *leftPanelLayout_f;
    QGroupBox *groupBox_ajout_f;
    QVBoxLayout *ajoutFormLayout_f;
    QLabel *label_f;
    QLineEdit *lineEdit_titre_add_f;
    QLabel *label_date_add_f;
    QLineEdit *lineEdit_montant_add_f;
    QLabel *label_montant_add_f;
    QDateEdit *dateEdit_add_f;
    QLabel *label_type_add_f;
    QComboBox *comboBox_type_add_f;
    QLabel *label_2_f;
    QComboBox *comboBox_sous_type_add_f;
    QLabel *label_3_f;
    QComboBox *comboBox_id_entite_f;
    QLabel *label_statut_add_f;
    QComboBox *comboBox_statut_add_f;
    QLabel *label_description_add_f;
    QLineEdit *lineEdit_description_add_f;
    QSpacerItem *verticalSpacer_add_f;
    QPushButton *pushButton_ajouter_f;
    QPushButton *pushButton_renouveler_f;
    QPushButton *pushButton_supprimer_f;
    QPushButton *pushButton_modifier_f;
    QFrame *centerPanel_f;
    QVBoxLayout *centerPanelLayout_f;
    QFrame *searchFrame_f;
    QHBoxLayout *searchLayout_f;
    QLineEdit *lineEdit_recherche_f;
    QComboBox *comboBox_tri_f;
    QPushButton *pushButton_reset_filtres_f;
    QGroupBox *groupBox_liste_f;
    QVBoxLayout *listeLayout_f;
    QTableWidget *tableWidget_transactions_f;
    QFrame *statsFrame_f;
    QHBoxLayout *statsLayout_f;
    QFrame *statCard1_f;
    QVBoxLayout *statCard1Layout_f;
    QLabel *label_total_count_f;
    QLabel *label_total_text_f;
    QFrame *statCard2_f;
    QVBoxLayout *statCard2Layout_f;
    QLabel *label_recettes_value_f;
    QLabel *label_recettes_text_f;
    QFrame *statCard3_f;
    QVBoxLayout *statCard3Layout_f;
    QLabel *label_depenses_value_f;
    QLabel *label_depenses_text_f;
    QFrame *statCard4_f;
    QVBoxLayout *statCard4Layout_f;
    QLabel *label_balance_value_f;
    QLabel *label_balance_text_f;
    QSpacerItem *horizontalSpacer_stats_f;
    QPushButton *pushButton_archiver_f;
    QPushButton *pushButton_exporter_pdf_f;
    QPushButton *pushButton_statistiques_f;

    void setupUi(QMainWindow *employees)
    {
        if (employees->objectName().isEmpty())
            employees->setObjectName("employees");
        employees->resize(1400, 900);
        employees->setMinimumSize(QSize(1100, 700));
        centralwidget = new QWidget(employees);
        centralwidget->setObjectName("centralwidget");
        verticalLayout = new QVBoxLayout(centralwidget);
        verticalLayout->setSpacing(0);
        verticalLayout->setObjectName("verticalLayout");
        verticalLayout->setContentsMargins(0, 0, 0, 0);
        stackedWidget = new QStackedWidget(centralwidget);
        stackedWidget->setObjectName("stackedWidget");
        page_login = new QWidget();
        page_login->setObjectName("page_login");
        verticalLayout_login = new QVBoxLayout(page_login);
        verticalLayout_login->setSpacing(0);
        verticalLayout_login->setObjectName("verticalLayout_login");
        verticalLayout_login->setContentsMargins(0, 0, 0, 0);
        frame_login = new QFrame(page_login);
        frame_login->setObjectName("frame_login");
        frame_login->setFrameShape(QFrame::Shape::NoFrame);
        verticalLayout_2 = new QVBoxLayout(frame_login);
        verticalLayout_2->setObjectName("verticalLayout_2");
        verticalLayout_2->setContentsMargins(0, 0, 0, 0);
        verticalSpacer_top_login = new QSpacerItem(20, 40, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);

        verticalLayout_2->addItem(verticalSpacer_top_login);

        horizontalLayout_login = new QHBoxLayout();
        horizontalLayout_login->setObjectName("horizontalLayout_login");
        horizontalLayout_login->setContentsMargins(0, 0, 0, 0);
        horizontalSpacer_left_login = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        horizontalLayout_login->addItem(horizontalSpacer_left_login);

        frame_login_card = new QFrame(frame_login);
        frame_login_card->setObjectName("frame_login_card");
        frame_login_card->setMinimumSize(QSize(450, 820));
        frame_login_card->setMaximumSize(QSize(450, 820));
        frame_login_card->setFrameShape(QFrame::Shape::StyledPanel);
        frame_login_card->setFrameShadow(QFrame::Shadow::Raised);
        verticalLayout_3 = new QVBoxLayout(frame_login_card);
        verticalLayout_3->setSpacing(25);
        verticalLayout_3->setObjectName("verticalLayout_3");
        verticalLayout_3->setContentsMargins(40, 50, 40, 50);
        label_login_title = new QLabel(frame_login_card);
        label_login_title->setObjectName("label_login_title");
        label_login_title->setAlignment(Qt::AlignmentFlag::AlignCenter);

        verticalLayout_3->addWidget(label_login_title);

        label_login_subtitle = new QLabel(frame_login_card);
        label_login_subtitle->setObjectName("label_login_subtitle");
        label_login_subtitle->setAlignment(Qt::AlignmentFlag::AlignCenter);

        verticalLayout_3->addWidget(label_login_subtitle);

        verticalSpacer_2 = new QSpacerItem(20, 20, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);

        verticalLayout_3->addItem(verticalSpacer_2);

        label_cin_login = new QLabel(frame_login_card);
        label_cin_login->setObjectName("label_cin_login");

        verticalLayout_3->addWidget(label_cin_login);

        lineEdit_cin_login = new QLineEdit(frame_login_card);
        lineEdit_cin_login->setObjectName("lineEdit_cin_login");
        lineEdit_cin_login->setMinimumSize(QSize(0, 45));

        verticalLayout_3->addWidget(lineEdit_cin_login);

        label_password_login = new QLabel(frame_login_card);
        label_password_login->setObjectName("label_password_login");

        verticalLayout_3->addWidget(label_password_login);

        lineEdit_password_login = new QLineEdit(frame_login_card);
        lineEdit_password_login->setObjectName("lineEdit_password_login");
        lineEdit_password_login->setMinimumSize(QSize(0, 45));
        lineEdit_password_login->setEchoMode(QLineEdit::EchoMode::Password);

        verticalLayout_3->addWidget(lineEdit_password_login);

        pushButton_mot_de_passe_oublie = new QPushButton(frame_login_card);
        pushButton_mot_de_passe_oublie->setObjectName("pushButton_mot_de_passe_oublie");
        pushButton_mot_de_passe_oublie->setFlat(true);

        verticalLayout_3->addWidget(pushButton_mot_de_passe_oublie);

        verticalSpacer_3 = new QSpacerItem(20, 20, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);

        verticalLayout_3->addItem(verticalSpacer_3);

        pushButton_connexion = new QPushButton(frame_login_card);
        pushButton_connexion->setObjectName("pushButton_connexion");
        pushButton_connexion->setMinimumSize(QSize(0, 50));

        verticalLayout_3->addWidget(pushButton_connexion);

        pushButton_empreinte = new QPushButton(frame_login_card);
        pushButton_empreinte->setObjectName("pushButton_empreinte");
        pushButton_empreinte->setMinimumSize(QSize(0, 45));

        verticalLayout_3->addWidget(pushButton_empreinte);

        label_captcha_title = new QLabel(frame_login_card);
        label_captcha_title->setObjectName("label_captcha_title");

        verticalLayout_3->addWidget(label_captcha_title);

        horizontalLayout_captcha = new QHBoxLayout();
        horizontalLayout_captcha->setObjectName("horizontalLayout_captcha");
        label_captcha_image = new QLabel(frame_login_card);
        label_captcha_image->setObjectName("label_captcha_image");
        label_captcha_image->setMinimumSize(QSize(200, 60));
        label_captcha_image->setFrameShape(QFrame::Shape::Box);
        label_captcha_image->setAlignment(Qt::AlignmentFlag::AlignCenter);

        horizontalLayout_captcha->addWidget(label_captcha_image);

        pushButton_refresh_captcha = new QPushButton(frame_login_card);
        pushButton_refresh_captcha->setObjectName("pushButton_refresh_captcha");
        pushButton_refresh_captcha->setMinimumSize(QSize(45, 45));
        pushButton_refresh_captcha->setMaximumSize(QSize(45, 45));

        horizontalLayout_captcha->addWidget(pushButton_refresh_captcha);


        verticalLayout_3->addLayout(horizontalLayout_captcha);

        lineEdit_captcha_input = new QLineEdit(frame_login_card);
        lineEdit_captcha_input->setObjectName("lineEdit_captcha_input");
        lineEdit_captcha_input->setMinimumSize(QSize(0, 45));

        verticalLayout_3->addWidget(lineEdit_captcha_input);

        frame_separator_login = new QFrame(frame_login_card);
        frame_separator_login->setObjectName("frame_separator_login");
        frame_separator_login->setFrameShape(QFrame::Shape::HLine);
        frame_separator_login->setFrameShadow(QFrame::Shadow::Sunken);

        verticalLayout_3->addWidget(frame_separator_login);

        pushButton_creer_compte = new QPushButton(frame_login_card);
        pushButton_creer_compte->setObjectName("pushButton_creer_compte");
        pushButton_creer_compte->setMinimumSize(QSize(0, 45));
        pushButton_creer_compte->setFlat(false);

        verticalLayout_3->addWidget(pushButton_creer_compte);


        horizontalLayout_login->addWidget(frame_login_card);

        horizontalSpacer_right_login = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        horizontalLayout_login->addItem(horizontalSpacer_right_login);


        verticalLayout_2->addLayout(horizontalLayout_login);

        verticalSpacer_bottom_login = new QSpacerItem(20, 40, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);

        verticalLayout_2->addItem(verticalSpacer_bottom_login);


        verticalLayout_login->addWidget(frame_login);

        stackedWidget->addWidget(page_login);
        page_create_account = new QWidget();
        page_create_account->setObjectName("page_create_account");
        verticalLayout_create = new QVBoxLayout(page_create_account);
        verticalLayout_create->setSpacing(0);
        verticalLayout_create->setObjectName("verticalLayout_create");
        verticalLayout_create->setContentsMargins(0, 0, 0, 0);
        frame_create_bg = new QFrame(page_create_account);
        frame_create_bg->setObjectName("frame_create_bg");
        frame_create_bg->setFrameShape(QFrame::Shape::NoFrame);
        vl_create_outer = new QVBoxLayout(frame_create_bg);
        vl_create_outer->setObjectName("vl_create_outer");
        vl_create_outer->setContentsMargins(0, 0, 0, 0);
        vSpacer_top_create = new QSpacerItem(20, 30, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);

        vl_create_outer->addItem(vSpacer_top_create);

        hl_create_center = new QHBoxLayout();
        hl_create_center->setObjectName("hl_create_center");
        hl_create_center->setContentsMargins(0, 0, 0, 0);
        hSpacer_left_create = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        hl_create_center->addItem(hSpacer_left_create);

        frame_create_card = new QFrame(frame_create_bg);
        frame_create_card->setObjectName("frame_create_card");
        frame_create_card->setMinimumSize(QSize(540, 720));
        frame_create_card->setMaximumSize(QSize(540, 720));
        frame_create_card->setFrameShape(QFrame::Shape::StyledPanel);
        frame_create_card->setFrameShadow(QFrame::Shadow::Raised);
        vl_create_card = new QVBoxLayout(frame_create_card);
        vl_create_card->setSpacing(12);
        vl_create_card->setObjectName("vl_create_card");
        vl_create_card->setContentsMargins(40, 35, 40, 35);
        label_create_title = new QLabel(frame_create_card);
        label_create_title->setObjectName("label_create_title");
        label_create_title->setAlignment(Qt::AlignmentFlag::AlignCenter);

        vl_create_card->addWidget(label_create_title);

        label_create_subtitle = new QLabel(frame_create_card);
        label_create_subtitle->setObjectName("label_create_subtitle");
        label_create_subtitle->setAlignment(Qt::AlignmentFlag::AlignCenter);
        label_create_subtitle->setWordWrap(true);

        vl_create_card->addWidget(label_create_subtitle);

        frame_sep_create_top = new QFrame(frame_create_card);
        frame_sep_create_top->setObjectName("frame_sep_create_top");
        frame_sep_create_top->setFrameShape(QFrame::Shape::HLine);
        frame_sep_create_top->setFrameShadow(QFrame::Shadow::Sunken);

        vl_create_card->addWidget(frame_sep_create_top);

        label_cin_create = new QLabel(frame_create_card);
        label_cin_create->setObjectName("label_cin_create");

        vl_create_card->addWidget(label_cin_create);

        lineEdit_cin_create = new QLineEdit(frame_create_card);
        lineEdit_cin_create->setObjectName("lineEdit_cin_create");
        lineEdit_cin_create->setMinimumSize(QSize(0, 42));

        vl_create_card->addWidget(lineEdit_cin_create);

        label_role_create = new QLabel(frame_create_card);
        label_role_create->setObjectName("label_role_create");

        vl_create_card->addWidget(label_role_create);

        comboBox_role_create = new QComboBox(frame_create_card);
        comboBox_role_create->addItem(QString());
        comboBox_role_create->addItem(QString());
        comboBox_role_create->addItem(QString());
        comboBox_role_create->addItem(QString());
        comboBox_role_create->addItem(QString());
        comboBox_role_create->setObjectName("comboBox_role_create");
        comboBox_role_create->setMinimumSize(QSize(0, 42));

        vl_create_card->addWidget(comboBox_role_create);

        label_password_create = new QLabel(frame_create_card);
        label_password_create->setObjectName("label_password_create");

        vl_create_card->addWidget(label_password_create);

        lineEdit_password_create = new QLineEdit(frame_create_card);
        lineEdit_password_create->setObjectName("lineEdit_password_create");
        lineEdit_password_create->setMinimumSize(QSize(0, 42));
        lineEdit_password_create->setEchoMode(QLineEdit::EchoMode::Password);

        vl_create_card->addWidget(lineEdit_password_create);

        label_confirm_password_create = new QLabel(frame_create_card);
        label_confirm_password_create->setObjectName("label_confirm_password_create");

        vl_create_card->addWidget(label_confirm_password_create);

        lineEdit_confirm_password_create = new QLineEdit(frame_create_card);
        lineEdit_confirm_password_create->setObjectName("lineEdit_confirm_password_create");
        lineEdit_confirm_password_create->setMinimumSize(QSize(0, 42));
        lineEdit_confirm_password_create->setEchoMode(QLineEdit::EchoMode::Password);

        vl_create_card->addWidget(lineEdit_confirm_password_create);

        frame_sep_create_mid = new QFrame(frame_create_card);
        frame_sep_create_mid->setObjectName("frame_sep_create_mid");
        frame_sep_create_mid->setFrameShape(QFrame::Shape::HLine);
        frame_sep_create_mid->setFrameShadow(QFrame::Shadow::Sunken);

        vl_create_card->addWidget(frame_sep_create_mid);

        label_security_hint_create = new QLabel(frame_create_card);
        label_security_hint_create->setObjectName("label_security_hint_create");
        label_security_hint_create->setWordWrap(true);

        vl_create_card->addWidget(label_security_hint_create);

        label_q1_create = new QLabel(frame_create_card);
        label_q1_create->setObjectName("label_q1_create");

        vl_create_card->addWidget(label_q1_create);

        lineEdit_reponse1_create = new QLineEdit(frame_create_card);
        lineEdit_reponse1_create->setObjectName("lineEdit_reponse1_create");
        lineEdit_reponse1_create->setMinimumSize(QSize(0, 40));

        vl_create_card->addWidget(lineEdit_reponse1_create);

        label_q2_create = new QLabel(frame_create_card);
        label_q2_create->setObjectName("label_q2_create");

        vl_create_card->addWidget(label_q2_create);

        lineEdit_reponse2_create = new QLineEdit(frame_create_card);
        lineEdit_reponse2_create->setObjectName("lineEdit_reponse2_create");
        lineEdit_reponse2_create->setMinimumSize(QSize(0, 40));

        vl_create_card->addWidget(lineEdit_reponse2_create);

        label_q3_create = new QLabel(frame_create_card);
        label_q3_create->setObjectName("label_q3_create");

        vl_create_card->addWidget(label_q3_create);

        lineEdit_reponse3_create = new QLineEdit(frame_create_card);
        lineEdit_reponse3_create->setObjectName("lineEdit_reponse3_create");
        lineEdit_reponse3_create->setMinimumSize(QSize(0, 40));

        vl_create_card->addWidget(lineEdit_reponse3_create);

        vSpacer_create_mid = new QSpacerItem(20, 8, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);

        vl_create_card->addItem(vSpacer_create_mid);

        pushButton_save_account = new QPushButton(frame_create_card);
        pushButton_save_account->setObjectName("pushButton_save_account");
        pushButton_save_account->setMinimumSize(QSize(0, 50));

        vl_create_card->addWidget(pushButton_save_account);

        pushButton_retour_login_create = new QPushButton(frame_create_card);
        pushButton_retour_login_create->setObjectName("pushButton_retour_login_create");
        pushButton_retour_login_create->setMinimumSize(QSize(0, 38));
        pushButton_retour_login_create->setFlat(true);

        vl_create_card->addWidget(pushButton_retour_login_create);


        hl_create_center->addWidget(frame_create_card);

        hSpacer_right_create = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        hl_create_center->addItem(hSpacer_right_create);


        vl_create_outer->addLayout(hl_create_center);

        vSpacer_bot_create = new QSpacerItem(20, 30, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);

        vl_create_outer->addItem(vSpacer_bot_create);


        verticalLayout_create->addWidget(frame_create_bg);

        stackedWidget->addWidget(page_create_account);
        page_password_recovery = new QWidget();
        page_password_recovery->setObjectName("page_password_recovery");
        verticalLayout_recovery = new QVBoxLayout(page_password_recovery);
        verticalLayout_recovery->setSpacing(0);
        verticalLayout_recovery->setObjectName("verticalLayout_recovery");
        verticalLayout_recovery->setContentsMargins(0, 0, 0, 0);
        frame_recovery = new QFrame(page_password_recovery);
        frame_recovery->setObjectName("frame_recovery");
        frame_recovery->setFrameShape(QFrame::Shape::NoFrame);
        verticalLayout_4 = new QVBoxLayout(frame_recovery);
        verticalLayout_4->setObjectName("verticalLayout_4");
        verticalLayout_4->setContentsMargins(0, 0, 0, 0);
        verticalSpacer_top_recovery = new QSpacerItem(20, 40, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);

        verticalLayout_4->addItem(verticalSpacer_top_recovery);

        horizontalLayout_recovery = new QHBoxLayout();
        horizontalLayout_recovery->setObjectName("horizontalLayout_recovery");
        horizontalLayout_recovery->setContentsMargins(0, 0, 0, 0);
        horizontalSpacer_left_recovery = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        horizontalLayout_recovery->addItem(horizontalSpacer_left_recovery);

        frame_recovery_card = new QFrame(frame_recovery);
        frame_recovery_card->setObjectName("frame_recovery_card");
        frame_recovery_card->setMinimumSize(QSize(500, 650));
        frame_recovery_card->setMaximumSize(QSize(500, 650));
        frame_recovery_card->setFrameShape(QFrame::Shape::StyledPanel);
        frame_recovery_card->setFrameShadow(QFrame::Shadow::Raised);
        verticalLayout_5 = new QVBoxLayout(frame_recovery_card);
        verticalLayout_5->setSpacing(20);
        verticalLayout_5->setObjectName("verticalLayout_5");
        verticalLayout_5->setContentsMargins(40, 40, 40, 40);
        label_recovery_title = new QLabel(frame_recovery_card);
        label_recovery_title->setObjectName("label_recovery_title");
        label_recovery_title->setAlignment(Qt::AlignmentFlag::AlignCenter);

        verticalLayout_5->addWidget(label_recovery_title);

        label_recovery_subtitle = new QLabel(frame_recovery_card);
        label_recovery_subtitle->setObjectName("label_recovery_subtitle");
        label_recovery_subtitle->setAlignment(Qt::AlignmentFlag::AlignCenter);
        label_recovery_subtitle->setWordWrap(true);

        verticalLayout_5->addWidget(label_recovery_subtitle);

        verticalSpacer_4 = new QSpacerItem(20, 10, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);

        verticalLayout_5->addItem(verticalSpacer_4);

        label_cin_recovery = new QLabel(frame_recovery_card);
        label_cin_recovery->setObjectName("label_cin_recovery");

        verticalLayout_5->addWidget(label_cin_recovery);

        lineEdit_cin_recovery = new QLineEdit(frame_recovery_card);
        lineEdit_cin_recovery->setObjectName("lineEdit_cin_recovery");
        lineEdit_cin_recovery->setMinimumSize(QSize(0, 40));

        verticalLayout_5->addWidget(lineEdit_cin_recovery);

        label_question1 = new QLabel(frame_recovery_card);
        label_question1->setObjectName("label_question1");
        label_question1->setWordWrap(true);

        verticalLayout_5->addWidget(label_question1);

        lineEdit_reponse1 = new QLineEdit(frame_recovery_card);
        lineEdit_reponse1->setObjectName("lineEdit_reponse1");
        lineEdit_reponse1->setMinimumSize(QSize(0, 40));

        verticalLayout_5->addWidget(lineEdit_reponse1);

        label_question2 = new QLabel(frame_recovery_card);
        label_question2->setObjectName("label_question2");
        label_question2->setWordWrap(true);

        verticalLayout_5->addWidget(label_question2);

        lineEdit_reponse2 = new QLineEdit(frame_recovery_card);
        lineEdit_reponse2->setObjectName("lineEdit_reponse2");
        lineEdit_reponse2->setMinimumSize(QSize(0, 40));

        verticalLayout_5->addWidget(lineEdit_reponse2);

        label_question3 = new QLabel(frame_recovery_card);
        label_question3->setObjectName("label_question3");
        label_question3->setWordWrap(true);

        verticalLayout_5->addWidget(label_question3);

        lineEdit_reponse3 = new QLineEdit(frame_recovery_card);
        lineEdit_reponse3->setObjectName("lineEdit_reponse3");
        lineEdit_reponse3->setMinimumSize(QSize(0, 40));

        verticalLayout_5->addWidget(lineEdit_reponse3);

        verticalSpacer_5 = new QSpacerItem(20, 10, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);

        verticalLayout_5->addItem(verticalSpacer_5);

        pushButton_verifier_reponses = new QPushButton(frame_recovery_card);
        pushButton_verifier_reponses->setObjectName("pushButton_verifier_reponses");
        pushButton_verifier_reponses->setMinimumSize(QSize(0, 50));

        verticalLayout_5->addWidget(pushButton_verifier_reponses);

        pushButton_retour_login = new QPushButton(frame_recovery_card);
        pushButton_retour_login->setObjectName("pushButton_retour_login");
        pushButton_retour_login->setMinimumSize(QSize(0, 40));
        pushButton_retour_login->setFlat(true);

        verticalLayout_5->addWidget(pushButton_retour_login);


        horizontalLayout_recovery->addWidget(frame_recovery_card);

        horizontalSpacer_right_recovery = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        horizontalLayout_recovery->addItem(horizontalSpacer_right_recovery);


        verticalLayout_4->addLayout(horizontalLayout_recovery);

        verticalSpacer_bottom_recovery = new QSpacerItem(20, 40, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);

        verticalLayout_4->addItem(verticalSpacer_bottom_recovery);


        verticalLayout_recovery->addWidget(frame_recovery);

        stackedWidget->addWidget(page_password_recovery);
        page_main = new QWidget();
        page_main->setObjectName("page_main");
        verticalLayout_main = new QVBoxLayout(page_main);
        verticalLayout_main->setSpacing(0);
        verticalLayout_main->setObjectName("verticalLayout_main");
        verticalLayout_main->setContentsMargins(0, 0, 0, 0);
        headerFrame = new QFrame(page_main);
        headerFrame->setObjectName("headerFrame");
        headerFrame->setMinimumSize(QSize(0, 72));
        headerFrame->setMaximumSize(QSize(16777215, 72));
        headerFrame->setFrameShape(QFrame::Shape::NoFrame);
        headerLayout = new QHBoxLayout(headerFrame);
        headerLayout->setSpacing(20);
        headerLayout->setObjectName("headerLayout");
        headerLayout->setContentsMargins(30, 15, 30, 15);
        label_logo = new QLabel(headerFrame);
        label_logo->setObjectName("label_logo");
        label_logo->setMinimumSize(QSize(48, 48));
        label_logo->setMaximumSize(QSize(48, 48));
        label_logo->setAlignment(Qt::AlignmentFlag::AlignCenter);

        headerLayout->addWidget(label_logo);

        titleLayout = new QVBoxLayout();
        titleLayout->setSpacing(3);
        titleLayout->setObjectName("titleLayout");
        titleLayout->setContentsMargins(0, 0, 0, 0);
        label_title = new QLabel(headerFrame);
        label_title->setObjectName("label_title");

        titleLayout->addWidget(label_title);

        label_subtitle = new QLabel(headerFrame);
        label_subtitle->setObjectName("label_subtitle");

        titleLayout->addWidget(label_subtitle);


        headerLayout->addLayout(titleLayout);

        headerSpacer = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        headerLayout->addItem(headerSpacer);

        userInfoLayout = new QVBoxLayout();
        userInfoLayout->setSpacing(4);
        userInfoLayout->setObjectName("userInfoLayout");
        userInfoLayout->setContentsMargins(0, 0, 0, 0);
        label_user_info = new QLabel(headerFrame);
        label_user_info->setObjectName("label_user_info");
        label_user_info->setAlignment(Qt::AlignmentFlag::AlignRight|Qt::AlignmentFlag::AlignTrailing|Qt::AlignmentFlag::AlignVCenter);

        userInfoLayout->addWidget(label_user_info);

        label_date_info = new QLabel(headerFrame);
        label_date_info->setObjectName("label_date_info");
        label_date_info->setAlignment(Qt::AlignmentFlag::AlignRight|Qt::AlignmentFlag::AlignTrailing|Qt::AlignmentFlag::AlignVCenter);

        userInfoLayout->addWidget(label_date_info);


        headerLayout->addLayout(userInfoLayout);

        pushButton_deconnexion = new QPushButton(headerFrame);
        pushButton_deconnexion->setObjectName("pushButton_deconnexion");
        pushButton_deconnexion->setMinimumSize(QSize(100, 40));

        headerLayout->addWidget(pushButton_deconnexion);


        verticalLayout_main->addWidget(headerFrame);

        navFrame = new QFrame(page_main);
        navFrame->setObjectName("navFrame");
        navFrame->setMinimumSize(QSize(0, 56));
        navFrame->setMaximumSize(QSize(16777215, 56));
        navFrame->setFrameShape(QFrame::Shape::NoFrame);
        navLayout = new QHBoxLayout(navFrame);
        navLayout->setSpacing(6);
        navLayout->setObjectName("navLayout");
        navLayout->setContentsMargins(30, 8, 30, 8);
        pushButton_nav_bateaux = new QPushButton(navFrame);
        pushButton_nav_bateaux->setObjectName("pushButton_nav_bateaux");
        pushButton_nav_bateaux->setMinimumSize(QSize(0, 38));
        pushButton_nav_bateaux->setCheckable(true);

        navLayout->addWidget(pushButton_nav_bateaux);

        pushButton_nav_pecheurs = new QPushButton(navFrame);
        pushButton_nav_pecheurs->setObjectName("pushButton_nav_pecheurs");
        pushButton_nav_pecheurs->setMinimumSize(QSize(0, 38));
        pushButton_nav_pecheurs->setCheckable(true);

        navLayout->addWidget(pushButton_nav_pecheurs);

        pushButton_nav_factures = new QPushButton(navFrame);
        pushButton_nav_factures->setObjectName("pushButton_nav_factures");
        pushButton_nav_factures->setMinimumSize(QSize(0, 38));
        pushButton_nav_factures->setCheckable(true);

        navLayout->addWidget(pushButton_nav_factures);

        pushButton_nav_captures = new QPushButton(navFrame);
        pushButton_nav_captures->setObjectName("pushButton_nav_captures");
        pushButton_nav_captures->setMinimumSize(QSize(0, 38));
        pushButton_nav_captures->setCheckable(true);

        navLayout->addWidget(pushButton_nav_captures);

        pushButton_nav_employes = new QPushButton(navFrame);
        pushButton_nav_employes->setObjectName("pushButton_nav_employes");
        pushButton_nav_employes->setMinimumSize(QSize(0, 38));
        pushButton_nav_employes->setCheckable(true);
        pushButton_nav_employes->setChecked(true);

        navLayout->addWidget(pushButton_nav_employes);

        pushButton_nav_parkings = new QPushButton(navFrame);
        pushButton_nav_parkings->setObjectName("pushButton_nav_parkings");
        pushButton_nav_parkings->setMinimumSize(QSize(0, 38));
        pushButton_nav_parkings->setCheckable(true);

        navLayout->addWidget(pushButton_nav_parkings);

        navSpacer = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        navLayout->addItem(navSpacer);


        verticalLayout_main->addWidget(navFrame);

        mainContentLayout = new QHBoxLayout();
        mainContentLayout->setSpacing(20);
        mainContentLayout->setObjectName("mainContentLayout");
        mainContentLayout->setContentsMargins(20, 20, 20, 20);
        leftPanel = new QFrame(page_main);
        leftPanel->setObjectName("leftPanel");
        leftPanel->setMinimumSize(QSize(260, 0));
        leftPanel->setMaximumSize(QSize(300, 16777215));
        leftPanel->setFrameShape(QFrame::Shape::NoFrame);
        leftPanelLayout = new QVBoxLayout(leftPanel);
        leftPanelLayout->setSpacing(0);
        leftPanelLayout->setObjectName("leftPanelLayout");
        leftPanelLayout->setContentsMargins(0, 0, 0, 0);
        groupBox_ajout = new QGroupBox(leftPanel);
        groupBox_ajout->setObjectName("groupBox_ajout");
        ajoutLayout = new QVBoxLayout(groupBox_ajout);
        ajoutLayout->setSpacing(14);
        ajoutLayout->setObjectName("ajoutLayout");
        ajoutLayout->setContentsMargins(18, 20, 18, 18);
        formLayout_ajout = new QVBoxLayout();
        formLayout_ajout->setSpacing(10);
        formLayout_ajout->setObjectName("formLayout_ajout");
        formLayout_ajout->setContentsMargins(0, 0, 0, 0);
        label_nom_complet_ajout = new QLabel(groupBox_ajout);
        label_nom_complet_ajout->setObjectName("label_nom_complet_ajout");

        formLayout_ajout->addWidget(label_nom_complet_ajout);

        lineEdit_nom_complet_ajout = new QLineEdit(groupBox_ajout);
        lineEdit_nom_complet_ajout->setObjectName("lineEdit_nom_complet_ajout");

        formLayout_ajout->addWidget(lineEdit_nom_complet_ajout);

        label_date_naissance_ajout = new QLabel(groupBox_ajout);
        label_date_naissance_ajout->setObjectName("label_date_naissance_ajout");

        formLayout_ajout->addWidget(label_date_naissance_ajout);

        dateEdit_date_naissance_ajout = new QDateEdit(groupBox_ajout);
        dateEdit_date_naissance_ajout->setObjectName("dateEdit_date_naissance_ajout");
        dateEdit_date_naissance_ajout->setCalendarPopup(true);

        formLayout_ajout->addWidget(dateEdit_date_naissance_ajout);

        label_cin_ajout = new QLabel(groupBox_ajout);
        label_cin_ajout->setObjectName("label_cin_ajout");

        formLayout_ajout->addWidget(label_cin_ajout);

        lineEdit_cin_ajout = new QLineEdit(groupBox_ajout);
        lineEdit_cin_ajout->setObjectName("lineEdit_cin_ajout");

        formLayout_ajout->addWidget(lineEdit_cin_ajout);

        label_poste_ajout = new QLabel(groupBox_ajout);
        label_poste_ajout->setObjectName("label_poste_ajout");

        formLayout_ajout->addWidget(label_poste_ajout);

        comboBox_poste_ajout = new QComboBox(groupBox_ajout);
        comboBox_poste_ajout->addItem(QString());
        comboBox_poste_ajout->addItem(QString());
        comboBox_poste_ajout->addItem(QString());
        comboBox_poste_ajout->addItem(QString());
        comboBox_poste_ajout->addItem(QString());
        comboBox_poste_ajout->setObjectName("comboBox_poste_ajout");

        formLayout_ajout->addWidget(comboBox_poste_ajout);

        label_statut_ajout = new QLabel(groupBox_ajout);
        label_statut_ajout->setObjectName("label_statut_ajout");

        formLayout_ajout->addWidget(label_statut_ajout);

        comboBox_statut_ajout = new QComboBox(groupBox_ajout);
        comboBox_statut_ajout->addItem(QString());
        comboBox_statut_ajout->addItem(QString());
        comboBox_statut_ajout->addItem(QString());
        comboBox_statut_ajout->setObjectName("comboBox_statut_ajout");

        formLayout_ajout->addWidget(comboBox_statut_ajout);

        label_telephone_ajout = new QLabel(groupBox_ajout);
        label_telephone_ajout->setObjectName("label_telephone_ajout");

        formLayout_ajout->addWidget(label_telephone_ajout);

        lineEdit_telephone_ajout = new QLineEdit(groupBox_ajout);
        lineEdit_telephone_ajout->setObjectName("lineEdit_telephone_ajout");

        formLayout_ajout->addWidget(lineEdit_telephone_ajout);

        label_adresse_ajout = new QLabel(groupBox_ajout);
        label_adresse_ajout->setObjectName("label_adresse_ajout");

        formLayout_ajout->addWidget(label_adresse_ajout);

        lineEdit_adresse_ajout = new QLineEdit(groupBox_ajout);
        lineEdit_adresse_ajout->setObjectName("lineEdit_adresse_ajout");

        formLayout_ajout->addWidget(lineEdit_adresse_ajout);

        label_salaire_ajout = new QLabel(groupBox_ajout);
        label_salaire_ajout->setObjectName("label_salaire_ajout");

        formLayout_ajout->addWidget(label_salaire_ajout);

        doubleSpinBox_salaire_ajout = new QDoubleSpinBox(groupBox_ajout);
        doubleSpinBox_salaire_ajout->setObjectName("doubleSpinBox_salaire_ajout");
        doubleSpinBox_salaire_ajout->setMinimum(0.000000000000000);
        doubleSpinBox_salaire_ajout->setMaximum(99999.990000000005239);
        doubleSpinBox_salaire_ajout->setSingleStep(100.000000000000000);

        formLayout_ajout->addWidget(doubleSpinBox_salaire_ajout);


        ajoutLayout->addLayout(formLayout_ajout);

        verticalSpacer_ajout = new QSpacerItem(20, 10, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);

        ajoutLayout->addItem(verticalSpacer_ajout);

        pushButton_ajouter = new QPushButton(groupBox_ajout);
        pushButton_ajouter->setObjectName("pushButton_ajouter");
        pushButton_ajouter->setMinimumSize(QSize(0, 40));

        ajoutLayout->addWidget(pushButton_ajouter);

        pushButton_modifier = new QPushButton(groupBox_ajout);
        pushButton_modifier->setObjectName("pushButton_modifier");
        pushButton_modifier->setEnabled(false);
        pushButton_modifier->setMinimumSize(QSize(0, 40));
        pushButton_modifier->setVisible(false);

        ajoutLayout->addWidget(pushButton_modifier);

        pushButton_supprimer = new QPushButton(groupBox_ajout);
        pushButton_supprimer->setObjectName("pushButton_supprimer");
        pushButton_supprimer->setEnabled(false);
        pushButton_supprimer->setMinimumSize(QSize(0, 38));
        pushButton_supprimer->setVisible(false);

        ajoutLayout->addWidget(pushButton_supprimer);

        pushButton_annuler = new QPushButton(groupBox_ajout);
        pushButton_annuler->setObjectName("pushButton_annuler");
        pushButton_annuler->setMinimumSize(QSize(0, 36));
        pushButton_annuler->setVisible(false);

        ajoutLayout->addWidget(pushButton_annuler);


        leftPanelLayout->addWidget(groupBox_ajout);


        mainContentLayout->addWidget(leftPanel);

        centerPanel = new QFrame(page_main);
        centerPanel->setObjectName("centerPanel");
        centerPanel->setFrameShape(QFrame::Shape::NoFrame);
        centerPanelLayout = new QVBoxLayout(centerPanel);
        centerPanelLayout->setSpacing(15);
        centerPanelLayout->setObjectName("centerPanelLayout");
        centerPanelLayout->setContentsMargins(0, 0, 0, 0);
        searchFrame = new QFrame(centerPanel);
        searchFrame->setObjectName("searchFrame");
        searchFrame->setFrameShape(QFrame::Shape::NoFrame);
        searchLayout = new QHBoxLayout(searchFrame);
        searchLayout->setSpacing(10);
        searchLayout->setObjectName("searchLayout");
        searchLayout->setContentsMargins(0, 0, 0, 0);
        lineEdit_recherche = new QLineEdit(searchFrame);
        lineEdit_recherche->setObjectName("lineEdit_recherche");
        lineEdit_recherche->setMinimumSize(QSize(0, 45));

        searchLayout->addWidget(lineEdit_recherche);

        comboBox_tri = new QComboBox(searchFrame);
        comboBox_tri->addItem(QString());
        comboBox_tri->addItem(QString());
        comboBox_tri->addItem(QString());
        comboBox_tri->addItem(QString());
        comboBox_tri->addItem(QString());
        comboBox_tri->setObjectName("comboBox_tri");
        comboBox_tri->setMinimumSize(QSize(220, 45));

        searchLayout->addWidget(comboBox_tri);

        pushButton_reset_filtres = new QPushButton(searchFrame);
        pushButton_reset_filtres->setObjectName("pushButton_reset_filtres");
        pushButton_reset_filtres->setMinimumSize(QSize(45, 45));
        pushButton_reset_filtres->setMaximumSize(QSize(45, 45));

        searchLayout->addWidget(pushButton_reset_filtres);


        centerPanelLayout->addWidget(searchFrame);

        groupBox_liste = new QGroupBox(centerPanel);
        groupBox_liste->setObjectName("groupBox_liste");
        listeLayout = new QVBoxLayout(groupBox_liste);
        listeLayout->setSpacing(0);
        listeLayout->setObjectName("listeLayout");
        listeLayout->setContentsMargins(10, 10, 10, 10);
        tableWidget_employes = new QTableWidget(groupBox_liste);
        if (tableWidget_employes->columnCount() < 9)
            tableWidget_employes->setColumnCount(9);
        QTableWidgetItem *__qtablewidgetitem = new QTableWidgetItem();
        tableWidget_employes->setHorizontalHeaderItem(0, __qtablewidgetitem);
        QTableWidgetItem *__qtablewidgetitem1 = new QTableWidgetItem();
        tableWidget_employes->setHorizontalHeaderItem(1, __qtablewidgetitem1);
        QTableWidgetItem *__qtablewidgetitem2 = new QTableWidgetItem();
        tableWidget_employes->setHorizontalHeaderItem(2, __qtablewidgetitem2);
        QTableWidgetItem *__qtablewidgetitem3 = new QTableWidgetItem();
        tableWidget_employes->setHorizontalHeaderItem(3, __qtablewidgetitem3);
        QTableWidgetItem *__qtablewidgetitem4 = new QTableWidgetItem();
        tableWidget_employes->setHorizontalHeaderItem(4, __qtablewidgetitem4);
        QTableWidgetItem *__qtablewidgetitem5 = new QTableWidgetItem();
        tableWidget_employes->setHorizontalHeaderItem(5, __qtablewidgetitem5);
        QTableWidgetItem *__qtablewidgetitem6 = new QTableWidgetItem();
        tableWidget_employes->setHorizontalHeaderItem(6, __qtablewidgetitem6);
        QTableWidgetItem *__qtablewidgetitem7 = new QTableWidgetItem();
        tableWidget_employes->setHorizontalHeaderItem(7, __qtablewidgetitem7);
        QTableWidgetItem *__qtablewidgetitem8 = new QTableWidgetItem();
        tableWidget_employes->setHorizontalHeaderItem(8, __qtablewidgetitem8);
        tableWidget_employes->setObjectName("tableWidget_employes");
        tableWidget_employes->setEditTriggers(QAbstractItemView::EditTrigger::NoEditTriggers);
        tableWidget_employes->setAlternatingRowColors(true);
        tableWidget_employes->setSelectionBehavior(QAbstractItemView::SelectionBehavior::SelectRows);
        tableWidget_employes->setShowGrid(false);
        tableWidget_employes->horizontalHeader()->setStretchLastSection(true);

        listeLayout->addWidget(tableWidget_employes);


        centerPanelLayout->addWidget(groupBox_liste);

        statsFrame = new QFrame(centerPanel);
        statsFrame->setObjectName("statsFrame");
        statsFrame->setFrameShape(QFrame::Shape::NoFrame);
        statsLayout = new QHBoxLayout(statsFrame);
        statsLayout->setSpacing(12);
        statsLayout->setObjectName("statsLayout");
        statsLayout->setContentsMargins(0, 0, 0, 0);
        statCard1 = new QFrame(statsFrame);
        statCard1->setObjectName("statCard1");
        statCard1->setMinimumSize(QSize(130, 68));
        statCard1->setFrameShape(QFrame::Shape::Box);
        statCard1->setFrameShadow(QFrame::Shadow::Raised);
        statCard1Layout = new QVBoxLayout(statCard1);
        statCard1Layout->setSpacing(2);
        statCard1Layout->setObjectName("statCard1Layout");
        statCard1Layout->setContentsMargins(10, 10, 10, 10);
        label_total_count = new QLabel(statCard1);
        label_total_count->setObjectName("label_total_count");
        label_total_count->setAlignment(Qt::AlignmentFlag::AlignCenter);

        statCard1Layout->addWidget(label_total_count);

        label_total_text = new QLabel(statCard1);
        label_total_text->setObjectName("label_total_text");
        label_total_text->setAlignment(Qt::AlignmentFlag::AlignCenter);

        statCard1Layout->addWidget(label_total_text);


        statsLayout->addWidget(statCard1);

        statCard2 = new QFrame(statsFrame);
        statCard2->setObjectName("statCard2");
        statCard2->setMinimumSize(QSize(130, 68));
        statCard2->setFrameShape(QFrame::Shape::Box);
        statCard2->setFrameShadow(QFrame::Shadow::Raised);
        statCard2Layout = new QVBoxLayout(statCard2);
        statCard2Layout->setSpacing(2);
        statCard2Layout->setObjectName("statCard2Layout");
        statCard2Layout->setContentsMargins(10, 10, 10, 10);
        label_actifs_count = new QLabel(statCard2);
        label_actifs_count->setObjectName("label_actifs_count");
        label_actifs_count->setAlignment(Qt::AlignmentFlag::AlignCenter);

        statCard2Layout->addWidget(label_actifs_count);

        label_actifs_text = new QLabel(statCard2);
        label_actifs_text->setObjectName("label_actifs_text");
        label_actifs_text->setAlignment(Qt::AlignmentFlag::AlignCenter);

        statCard2Layout->addWidget(label_actifs_text);


        statsLayout->addWidget(statCard2);

        statCard3 = new QFrame(statsFrame);
        statCard3->setObjectName("statCard3");
        statCard3->setMinimumSize(QSize(130, 68));
        statCard3->setFrameShape(QFrame::Shape::Box);
        statCard3->setFrameShadow(QFrame::Shadow::Raised);
        statCard3Layout = new QVBoxLayout(statCard3);
        statCard3Layout->setSpacing(2);
        statCard3Layout->setObjectName("statCard3Layout");
        statCard3Layout->setContentsMargins(10, 10, 10, 10);
        label_conge_count = new QLabel(statCard3);
        label_conge_count->setObjectName("label_conge_count");
        label_conge_count->setAlignment(Qt::AlignmentFlag::AlignCenter);

        statCard3Layout->addWidget(label_conge_count);

        label_conge_text = new QLabel(statCard3);
        label_conge_text->setObjectName("label_conge_text");
        label_conge_text->setAlignment(Qt::AlignmentFlag::AlignCenter);

        statCard3Layout->addWidget(label_conge_text);


        statsLayout->addWidget(statCard3);

        statCard4 = new QFrame(statsFrame);
        statCard4->setObjectName("statCard4");
        statCard4->setMinimumSize(QSize(130, 68));
        statCard4->setFrameShape(QFrame::Shape::Box);
        statCard4->setFrameShadow(QFrame::Shadow::Raised);
        statCard4Layout = new QVBoxLayout(statCard4);
        statCard4Layout->setSpacing(2);
        statCard4Layout->setObjectName("statCard4Layout");
        statCard4Layout->setContentsMargins(10, 10, 10, 10);
        label_suspendus_count = new QLabel(statCard4);
        label_suspendus_count->setObjectName("label_suspendus_count");
        label_suspendus_count->setAlignment(Qt::AlignmentFlag::AlignCenter);

        statCard4Layout->addWidget(label_suspendus_count);

        label_suspendus_text = new QLabel(statCard4);
        label_suspendus_text->setObjectName("label_suspendus_text");
        label_suspendus_text->setAlignment(Qt::AlignmentFlag::AlignCenter);

        statCard4Layout->addWidget(label_suspendus_text);


        statsLayout->addWidget(statCard4);

        horizontalSpacer_stats = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        statsLayout->addItem(horizontalSpacer_stats);

        pushButton_exporter = new QPushButton(statsFrame);
        pushButton_exporter->setObjectName("pushButton_exporter");
        pushButton_exporter->setMinimumSize(QSize(140, 45));

        statsLayout->addWidget(pushButton_exporter);

        pushButton_statistiques = new QPushButton(statsFrame);
        pushButton_statistiques->setObjectName("pushButton_statistiques");
        pushButton_statistiques->setMinimumSize(QSize(140, 45));

        statsLayout->addWidget(pushButton_statistiques);


        centerPanelLayout->addWidget(statsFrame);


        mainContentLayout->addWidget(centerPanel);

        mainContentLayout->setStretch(1, 1);

        verticalLayout_main->addLayout(mainContentLayout);

        verticalLayout_main->setStretch(2, 1);
        stackedWidget->addWidget(page_main);
        page_bateaux = new QWidget();
        page_bateaux->setObjectName("page_bateaux");
        verticalLayout_main_b = new QVBoxLayout(page_bateaux);
        verticalLayout_main_b->setSpacing(0);
        verticalLayout_main_b->setObjectName("verticalLayout_main_b");
        verticalLayout_main_b->setContentsMargins(0, 0, 0, 0);
        headerFrame_b = new QFrame(page_bateaux);
        headerFrame_b->setObjectName("headerFrame_b");
        headerFrame_b->setMinimumSize(QSize(0, 64));
        headerFrame_b->setMaximumSize(QSize(16777215, 64));
        headerFrame_b->setFrameShape(QFrame::Shape::NoFrame);
        headerLayout_b = new QHBoxLayout(headerFrame_b);
        headerLayout_b->setSpacing(14);
        headerLayout_b->setObjectName("headerLayout_b");
        headerLayout_b->setContentsMargins(20, 8, 16, 8);
        label_logo_b = new QLabel(headerFrame_b);
        label_logo_b->setObjectName("label_logo_b");
        label_logo_b->setMinimumSize(QSize(48, 48));
        label_logo_b->setMaximumSize(QSize(48, 48));
        label_logo_b->setAlignment(Qt::AlignmentFlag::AlignCenter);

        headerLayout_b->addWidget(label_logo_b);

        titleLayout_b = new QVBoxLayout();
        titleLayout_b->setSpacing(2);
        titleLayout_b->setObjectName("titleLayout_b");
        label_title_b = new QLabel(headerFrame_b);
        label_title_b->setObjectName("label_title_b");

        titleLayout_b->addWidget(label_title_b);

        label_subtitle_b = new QLabel(headerFrame_b);
        label_subtitle_b->setObjectName("label_subtitle_b");

        titleLayout_b->addWidget(label_subtitle_b);


        headerLayout_b->addLayout(titleLayout_b);

        headerSpacer_b = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        headerLayout_b->addItem(headerSpacer_b);

        pushButton_fullscreen = new QPushButton(headerFrame_b);
        pushButton_fullscreen->setObjectName("pushButton_fullscreen");
        pushButton_fullscreen->setMinimumSize(QSize(38, 38));
        pushButton_fullscreen->setMaximumSize(QSize(38, 38));

        headerLayout_b->addWidget(pushButton_fullscreen);

        userInfoLayout_b = new QVBoxLayout();
        userInfoLayout_b->setSpacing(3);
        userInfoLayout_b->setObjectName("userInfoLayout_b");
        label_user_info_b = new QLabel(headerFrame_b);
        label_user_info_b->setObjectName("label_user_info_b");
        label_user_info_b->setAlignment(Qt::AlignmentFlag::AlignRight|Qt::AlignmentFlag::AlignTrailing|Qt::AlignmentFlag::AlignVCenter);

        userInfoLayout_b->addWidget(label_user_info_b);

        label_date_info_b = new QLabel(headerFrame_b);
        label_date_info_b->setObjectName("label_date_info_b");
        label_date_info_b->setAlignment(Qt::AlignmentFlag::AlignRight|Qt::AlignmentFlag::AlignTrailing|Qt::AlignmentFlag::AlignVCenter);

        userInfoLayout_b->addWidget(label_date_info_b);


        headerLayout_b->addLayout(userInfoLayout_b);


        verticalLayout_main_b->addWidget(headerFrame_b);

        navFrame_b = new QFrame(page_bateaux);
        navFrame_b->setObjectName("navFrame_b");
        navFrame_b->setMinimumSize(QSize(0, 52));
        navFrame_b->setMaximumSize(QSize(16777215, 52));
        navFrame_b->setFrameShape(QFrame::Shape::NoFrame);
        navLayout_b = new QHBoxLayout(navFrame_b);
        navLayout_b->setSpacing(6);
        navLayout_b->setObjectName("navLayout_b");
        navLayout_b->setContentsMargins(16, 8, 16, 8);
        pushButton_nav_bateaux_b = new QPushButton(navFrame_b);
        pushButton_nav_bateaux_b->setObjectName("pushButton_nav_bateaux_b");
        pushButton_nav_bateaux_b->setCheckable(true);
        pushButton_nav_bateaux_b->setChecked(true);

        navLayout_b->addWidget(pushButton_nav_bateaux_b);

        pushButton_nav_pecheurs_b = new QPushButton(navFrame_b);
        pushButton_nav_pecheurs_b->setObjectName("pushButton_nav_pecheurs_b");
        pushButton_nav_pecheurs_b->setCheckable(true);

        navLayout_b->addWidget(pushButton_nav_pecheurs_b);

        pushButton_nav_factures_b = new QPushButton(navFrame_b);
        pushButton_nav_factures_b->setObjectName("pushButton_nav_factures_b");
        pushButton_nav_factures_b->setCheckable(true);

        navLayout_b->addWidget(pushButton_nav_factures_b);

        pushButton_nav_captures_b = new QPushButton(navFrame_b);
        pushButton_nav_captures_b->setObjectName("pushButton_nav_captures_b");
        pushButton_nav_captures_b->setCheckable(true);

        navLayout_b->addWidget(pushButton_nav_captures_b);

        pushButton_nav_employes_b = new QPushButton(navFrame_b);
        pushButton_nav_employes_b->setObjectName("pushButton_nav_employes_b");
        pushButton_nav_employes_b->setCheckable(true);

        navLayout_b->addWidget(pushButton_nav_employes_b);

        pushButton_nav_parkings_b = new QPushButton(navFrame_b);
        pushButton_nav_parkings_b->setObjectName("pushButton_nav_parkings_b");
        pushButton_nav_parkings_b->setCheckable(true);

        navLayout_b->addWidget(pushButton_nav_parkings_b);

        navSpacer_b = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        navLayout_b->addItem(navSpacer_b);


        verticalLayout_main_b->addWidget(navFrame_b);

        mainContentLayout_b = new QHBoxLayout();
        mainContentLayout_b->setSpacing(12);
        mainContentLayout_b->setObjectName("mainContentLayout_b");
        mainContentLayout_b->setContentsMargins(12, 12, 12, 8);
        leftPanel_b = new QFrame(page_bateaux);
        leftPanel_b->setObjectName("leftPanel_b");
        leftPanel_b->setMinimumSize(QSize(300, 0));
        leftPanel_b->setMaximumSize(QSize(380, 16777215));
        leftPanel_b->setFrameShape(QFrame::Shape::NoFrame);
        leftPanelLayout_b = new QVBoxLayout(leftPanel_b);
        leftPanelLayout_b->setSpacing(0);
        leftPanelLayout_b->setObjectName("leftPanelLayout_b");
        leftPanelLayout_b->setContentsMargins(0, 0, 0, 0);
        groupBox_ajout_b = new QGroupBox(leftPanel_b);
        groupBox_ajout_b->setObjectName("groupBox_ajout_b");
        ajoutLayout_b = new QVBoxLayout(groupBox_ajout_b);
        ajoutLayout_b->setSpacing(6);
        ajoutLayout_b->setObjectName("ajoutLayout_b");
        ajoutLayout_b->setContentsMargins(14, 14, 14, 14);
        label_nom_ajout = new QLabel(groupBox_ajout_b);
        label_nom_ajout->setObjectName("label_nom_ajout");

        ajoutLayout_b->addWidget(label_nom_ajout);

        lineEdit_nom_ajout = new QLineEdit(groupBox_ajout_b);
        lineEdit_nom_ajout->setObjectName("lineEdit_nom_ajout");

        ajoutLayout_b->addWidget(lineEdit_nom_ajout);

        label_type_ajout = new QLabel(groupBox_ajout_b);
        label_type_ajout->setObjectName("label_type_ajout");

        ajoutLayout_b->addWidget(label_type_ajout);

        comboBox_type_ajout = new QComboBox(groupBox_ajout_b);
        comboBox_type_ajout->addItem(QString());
        comboBox_type_ajout->addItem(QString());
        comboBox_type_ajout->addItem(QString());
        comboBox_type_ajout->addItem(QString());
        comboBox_type_ajout->addItem(QString());
        comboBox_type_ajout->addItem(QString());
        comboBox_type_ajout->addItem(QString());
        comboBox_type_ajout->setObjectName("comboBox_type_ajout");

        ajoutLayout_b->addWidget(comboBox_type_ajout);

        label_capacite_ajout = new QLabel(groupBox_ajout_b);
        label_capacite_ajout->setObjectName("label_capacite_ajout");

        ajoutLayout_b->addWidget(label_capacite_ajout);

        lineEdit_capacite_ajout = new QLineEdit(groupBox_ajout_b);
        lineEdit_capacite_ajout->setObjectName("lineEdit_capacite_ajout");

        ajoutLayout_b->addWidget(lineEdit_capacite_ajout);

        label_poids_ajout = new QLabel(groupBox_ajout_b);
        label_poids_ajout->setObjectName("label_poids_ajout");

        ajoutLayout_b->addWidget(label_poids_ajout);

        lineEdit_poids_ajout = new QLineEdit(groupBox_ajout_b);
        lineEdit_poids_ajout->setObjectName("lineEdit_poids_ajout");
        lineEdit_poids_ajout->setReadOnly(true);

        ajoutLayout_b->addWidget(lineEdit_poids_ajout);

        label_temperature_moteur = new QLabel(groupBox_ajout_b);
        label_temperature_moteur->setObjectName("label_temperature_moteur");

        ajoutLayout_b->addWidget(label_temperature_moteur);

        doubleSpinBox_temperature_moteur = new QDoubleSpinBox(groupBox_ajout_b);
        doubleSpinBox_temperature_moteur->setObjectName("doubleSpinBox_temperature_moteur");
        doubleSpinBox_temperature_moteur->setMaximum(200.000000000000000);

        ajoutLayout_b->addWidget(doubleSpinBox_temperature_moteur);

        label_pression_huile = new QLabel(groupBox_ajout_b);
        label_pression_huile->setObjectName("label_pression_huile");

        ajoutLayout_b->addWidget(label_pression_huile);

        doubleSpinBox_pression_huile = new QDoubleSpinBox(groupBox_ajout_b);
        doubleSpinBox_pression_huile->setObjectName("doubleSpinBox_pression_huile");
        doubleSpinBox_pression_huile->setMaximum(200.000000000000000);

        ajoutLayout_b->addWidget(doubleSpinBox_pression_huile);

        label_date_ajout = new QLabel(groupBox_ajout_b);
        label_date_ajout->setObjectName("label_date_ajout");

        ajoutLayout_b->addWidget(label_date_ajout);

        dateEdit_acquisition_ajout = new QDateTimeEdit(groupBox_ajout_b);
        dateEdit_acquisition_ajout->setObjectName("dateEdit_acquisition_ajout");
        dateEdit_acquisition_ajout->setCalendarPopup(true);

        ajoutLayout_b->addWidget(dateEdit_acquisition_ajout);

        label_statut_ajout_b = new QLabel(groupBox_ajout_b);
        label_statut_ajout_b->setObjectName("label_statut_ajout_b");

        ajoutLayout_b->addWidget(label_statut_ajout_b);

        comboBox_statut_ajout_b = new QComboBox(groupBox_ajout_b);
        comboBox_statut_ajout_b->addItem(QString());
        comboBox_statut_ajout_b->addItem(QString());
        comboBox_statut_ajout_b->addItem(QString());
        comboBox_statut_ajout_b->addItem(QString());
        comboBox_statut_ajout_b->setObjectName("comboBox_statut_ajout_b");

        ajoutLayout_b->addWidget(comboBox_statut_ajout_b);

        verticalSpacer_ajout_b = new QSpacerItem(20, 40, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);

        ajoutLayout_b->addItem(verticalSpacer_ajout_b);

        pushButton_ajouter_b = new QPushButton(groupBox_ajout_b);
        pushButton_ajouter_b->setObjectName("pushButton_ajouter_b");

        ajoutLayout_b->addWidget(pushButton_ajouter_b);

        pushButton_annuler_b = new QPushButton(groupBox_ajout_b);
        pushButton_annuler_b->setObjectName("pushButton_annuler_b");
        pushButton_annuler_b->setVisible(false);

        ajoutLayout_b->addWidget(pushButton_annuler_b);

        pushButton_supprimer_b = new QPushButton(groupBox_ajout_b);
        pushButton_supprimer_b->setObjectName("pushButton_supprimer_b");
        pushButton_supprimer_b->setVisible(false);

        ajoutLayout_b->addWidget(pushButton_supprimer_b);


        leftPanelLayout_b->addWidget(groupBox_ajout_b);


        mainContentLayout_b->addWidget(leftPanel_b);

        centerPanel_b = new QFrame(page_bateaux);
        centerPanel_b->setObjectName("centerPanel_b");
        centerPanel_b->setFrameShape(QFrame::Shape::NoFrame);
        centerPanelLayout_b = new QVBoxLayout(centerPanel_b);
        centerPanelLayout_b->setSpacing(10);
        centerPanelLayout_b->setObjectName("centerPanelLayout_b");
        centerPanelLayout_b->setContentsMargins(0, 0, 0, 0);
        searchFrame_b = new QFrame(centerPanel_b);
        searchFrame_b->setObjectName("searchFrame_b");
        searchFrame_b->setMaximumSize(QSize(16777215, 46));
        searchFrame_b->setFrameShape(QFrame::Shape::NoFrame);
        searchLayout_b = new QHBoxLayout(searchFrame_b);
        searchLayout_b->setSpacing(8);
        searchLayout_b->setObjectName("searchLayout_b");
        searchLayout_b->setContentsMargins(0, 0, 0, 0);
        lineEdit_recherche_b = new QLineEdit(searchFrame_b);
        lineEdit_recherche_b->setObjectName("lineEdit_recherche_b");

        searchLayout_b->addWidget(lineEdit_recherche_b);

        comboBox_tri_b = new QComboBox(searchFrame_b);
        comboBox_tri_b->addItem(QString());
        comboBox_tri_b->addItem(QString());
        comboBox_tri_b->addItem(QString());
        comboBox_tri_b->addItem(QString());
        comboBox_tri_b->addItem(QString());
        comboBox_tri_b->addItem(QString());
        comboBox_tri_b->addItem(QString());
        comboBox_tri_b->setObjectName("comboBox_tri_b");
        comboBox_tri_b->setMinimumSize(QSize(200, 0));

        searchLayout_b->addWidget(comboBox_tri_b);

        pushButton_reset_filtres_b = new QPushButton(searchFrame_b);
        pushButton_reset_filtres_b->setObjectName("pushButton_reset_filtres_b");
        pushButton_reset_filtres_b->setMinimumSize(QSize(38, 38));
        pushButton_reset_filtres_b->setMaximumSize(QSize(38, 38));

        searchLayout_b->addWidget(pushButton_reset_filtres_b);


        centerPanelLayout_b->addWidget(searchFrame_b);

        groupBox_liste_b = new QGroupBox(centerPanel_b);
        groupBox_liste_b->setObjectName("groupBox_liste_b");
        listeLayout_b = new QVBoxLayout(groupBox_liste_b);
        listeLayout_b->setSpacing(0);
        listeLayout_b->setObjectName("listeLayout_b");
        listeLayout_b->setContentsMargins(10, 10, 10, 10);
        tableWidget_bateaux = new QTableWidget(groupBox_liste_b);
        if (tableWidget_bateaux->columnCount() < 7)
            tableWidget_bateaux->setColumnCount(7);
        QTableWidgetItem *__qtablewidgetitem9 = new QTableWidgetItem();
        tableWidget_bateaux->setHorizontalHeaderItem(0, __qtablewidgetitem9);
        QTableWidgetItem *__qtablewidgetitem10 = new QTableWidgetItem();
        tableWidget_bateaux->setHorizontalHeaderItem(1, __qtablewidgetitem10);
        QTableWidgetItem *__qtablewidgetitem11 = new QTableWidgetItem();
        tableWidget_bateaux->setHorizontalHeaderItem(2, __qtablewidgetitem11);
        QTableWidgetItem *__qtablewidgetitem12 = new QTableWidgetItem();
        tableWidget_bateaux->setHorizontalHeaderItem(3, __qtablewidgetitem12);
        QTableWidgetItem *__qtablewidgetitem13 = new QTableWidgetItem();
        tableWidget_bateaux->setHorizontalHeaderItem(4, __qtablewidgetitem13);
        QTableWidgetItem *__qtablewidgetitem14 = new QTableWidgetItem();
        tableWidget_bateaux->setHorizontalHeaderItem(5, __qtablewidgetitem14);
        QTableWidgetItem *__qtablewidgetitem15 = new QTableWidgetItem();
        tableWidget_bateaux->setHorizontalHeaderItem(6, __qtablewidgetitem15);
        tableWidget_bateaux->setObjectName("tableWidget_bateaux");
        tableWidget_bateaux->setEditTriggers(QAbstractItemView::EditTrigger::NoEditTriggers);
        tableWidget_bateaux->setAlternatingRowColors(true);
        tableWidget_bateaux->setSelectionMode(QAbstractItemView::SelectionMode::SingleSelection);
        tableWidget_bateaux->setSelectionBehavior(QAbstractItemView::SelectionBehavior::SelectRows);
        tableWidget_bateaux->setShowGrid(true);
        tableWidget_bateaux->setRowCount(0);
        tableWidget_bateaux->setColumnCount(7);
        tableWidget_bateaux->horizontalHeader()->setStretchLastSection(true);

        listeLayout_b->addWidget(tableWidget_bateaux);


        centerPanelLayout_b->addWidget(groupBox_liste_b);

        stackedWidgetMetiers = new QStackedWidget(centerPanel_b);
        stackedWidgetMetiers->setObjectName("stackedWidgetMetiers");
        stackedWidgetMetiers->setVisible(false);
        pageChecklist = new QWidget();
        pageChecklist->setObjectName("pageChecklist");
        verticalLayout_checklist = new QVBoxLayout(pageChecklist);
        verticalLayout_checklist->setSpacing(12);
        verticalLayout_checklist->setObjectName("verticalLayout_checklist");
        verticalLayout_checklist->setContentsMargins(20, 20, 20, 20);
        labelChecklistTitre = new QLabel(pageChecklist);
        labelChecklistTitre->setObjectName("labelChecklistTitre");
        labelChecklistTitre->setAlignment(Qt::AlignmentFlag::AlignCenter);

        verticalLayout_checklist->addWidget(labelChecklistTitre);

        listWidgetChecklist = new QListWidget(pageChecklist);
        listWidgetChecklist->setObjectName("listWidgetChecklist");

        verticalLayout_checklist->addWidget(listWidgetChecklist);

        horizontalLayout_checklist_btns = new QHBoxLayout();
        horizontalLayout_checklist_btns->setSpacing(20);
        horizontalLayout_checklist_btns->setObjectName("horizontalLayout_checklist_btns");
        horizontalLayout_checklist_btns->setContentsMargins(-1, 10, -1, 10);
        btnChecklistToutCocher = new QPushButton(pageChecklist);
        btnChecklistToutCocher->setObjectName("btnChecklistToutCocher");

        horizontalLayout_checklist_btns->addWidget(btnChecklistToutCocher);

        horizontalSpacer_buttons = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        horizontalLayout_checklist_btns->addItem(horizontalSpacer_buttons);

        btnChecklistRetour = new QPushButton(pageChecklist);
        btnChecklistRetour->setObjectName("btnChecklistRetour");

        horizontalLayout_checklist_btns->addWidget(btnChecklistRetour);


        verticalLayout_checklist->addLayout(horizontalLayout_checklist_btns);

        verticalSpacer_large = new QSpacerItem(0, 60, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);

        verticalLayout_checklist->addItem(verticalSpacer_large);

        stackedWidgetMetiers->addWidget(pageChecklist);
        pagePrediction = new QWidget();
        pagePrediction->setObjectName("pagePrediction");
        horizontalLayout_prediction = new QHBoxLayout(pagePrediction);
        horizontalLayout_prediction->setSpacing(15);
        horizontalLayout_prediction->setObjectName("horizontalLayout_prediction");
        horizontalLayout_prediction->setContentsMargins(20, 20, 250, 80);
        groupBoxFacteurs = new QGroupBox(pagePrediction);
        groupBoxFacteurs->setObjectName("groupBoxFacteurs");
        verticalLayout_facteurs = new QVBoxLayout(groupBoxFacteurs);
        verticalLayout_facteurs->setObjectName("verticalLayout_facteurs");
        textEditFacteurs = new QTextEdit(groupBoxFacteurs);
        textEditFacteurs->setObjectName("textEditFacteurs");
        textEditFacteurs->setReadOnly(true);

        verticalLayout_facteurs->addWidget(textEditFacteurs);


        horizontalLayout_prediction->addWidget(groupBoxFacteurs);

        verticalLayout_right = new QVBoxLayout();
        verticalLayout_right->setObjectName("verticalLayout_right");
        labelPredictionTitre = new QLabel(pagePrediction);
        labelPredictionTitre->setObjectName("labelPredictionTitre");
        labelPredictionTitre->setAlignment(Qt::AlignmentFlag::AlignCenter);

        verticalLayout_right->addWidget(labelPredictionTitre);

        progressBarRisque = new QProgressBar(pagePrediction);
        progressBarRisque->setObjectName("progressBarRisque");
        progressBarRisque->setValue(0);

        verticalLayout_right->addWidget(progressBarRisque);

        graphicsViewPrediction = new QGraphicsView(pagePrediction);
        graphicsViewPrediction->setObjectName("graphicsViewPrediction");

        verticalLayout_right->addWidget(graphicsViewPrediction);

        btnPredictionRetour = new QPushButton(pagePrediction);
        btnPredictionRetour->setObjectName("btnPredictionRetour");

        verticalLayout_right->addWidget(btnPredictionRetour);


        horizontalLayout_prediction->addLayout(verticalLayout_right);

        stackedWidgetMetiers->addWidget(pagePrediction);

        centerPanelLayout_b->addWidget(stackedWidgetMetiers);

        statsFrame_b = new QFrame(centerPanel_b);
        statsFrame_b->setObjectName("statsFrame_b");
        statsFrame_b->setMinimumSize(QSize(0, 72));
        statsFrame_b->setMaximumSize(QSize(16777215, 80));
        statsFrame_b->setFrameShape(QFrame::Shape::NoFrame);
        statsLayout_b = new QHBoxLayout(statsFrame_b);
        statsLayout_b->setSpacing(8);
        statsLayout_b->setObjectName("statsLayout_b");
        statsLayout_b->setContentsMargins(0, 0, 0, 9);
        statCard1_b = new QFrame(statsFrame_b);
        statCard1_b->setObjectName("statCard1_b");
        statCard1_b->setMinimumSize(QSize(110, 68));
        statCard1_b->setFrameShape(QFrame::Shape::Box);
        statCard1_b->setFrameShadow(QFrame::Shadow::Raised);
        statCard1Layout_b = new QVBoxLayout(statCard1_b);
        statCard1Layout_b->setSpacing(4);
        statCard1Layout_b->setObjectName("statCard1Layout_b");
        statCard1Layout_b->setContentsMargins(10, 10, 10, 10);
        label_total_count_b = new QLabel(statCard1_b);
        label_total_count_b->setObjectName("label_total_count_b");
        label_total_count_b->setAlignment(Qt::AlignmentFlag::AlignCenter);

        statCard1Layout_b->addWidget(label_total_count_b);

        label_total_text_b = new QLabel(statCard1_b);
        label_total_text_b->setObjectName("label_total_text_b");
        label_total_text_b->setAlignment(Qt::AlignmentFlag::AlignCenter);

        statCard1Layout_b->addWidget(label_total_text_b);


        statsLayout_b->addWidget(statCard1_b);

        statCard2_b = new QFrame(statsFrame_b);
        statCard2_b->setObjectName("statCard2_b");
        statCard2_b->setMinimumSize(QSize(110, 68));
        statCard2_b->setFrameShape(QFrame::Shape::Box);
        statCard2_b->setFrameShadow(QFrame::Shadow::Raised);
        statCard2Layout_b = new QVBoxLayout(statCard2_b);
        statCard2Layout_b->setSpacing(4);
        statCard2Layout_b->setObjectName("statCard2Layout_b");
        statCard2Layout_b->setContentsMargins(10, 10, 10, 10);
        label_actifs_count_b = new QLabel(statCard2_b);
        label_actifs_count_b->setObjectName("label_actifs_count_b");
        label_actifs_count_b->setAlignment(Qt::AlignmentFlag::AlignCenter);

        statCard2Layout_b->addWidget(label_actifs_count_b);

        label_actifs_text_b = new QLabel(statCard2_b);
        label_actifs_text_b->setObjectName("label_actifs_text_b");
        label_actifs_text_b->setAlignment(Qt::AlignmentFlag::AlignCenter);

        statCard2Layout_b->addWidget(label_actifs_text_b);


        statsLayout_b->addWidget(statCard2_b);

        statCard3_b = new QFrame(statsFrame_b);
        statCard3_b->setObjectName("statCard3_b");
        statCard3_b->setMinimumSize(QSize(110, 68));
        statCard3_b->setFrameShape(QFrame::Shape::Box);
        statCard3_b->setFrameShadow(QFrame::Shadow::Raised);
        statCard3Layout_b = new QVBoxLayout(statCard3_b);
        statCard3Layout_b->setSpacing(4);
        statCard3Layout_b->setObjectName("statCard3Layout_b");
        statCard3Layout_b->setContentsMargins(10, 10, 10, 10);
        label_enmer_count = new QLabel(statCard3_b);
        label_enmer_count->setObjectName("label_enmer_count");
        label_enmer_count->setAlignment(Qt::AlignmentFlag::AlignCenter);

        statCard3Layout_b->addWidget(label_enmer_count);

        label_enmer_text = new QLabel(statCard3_b);
        label_enmer_text->setObjectName("label_enmer_text");
        label_enmer_text->setAlignment(Qt::AlignmentFlag::AlignCenter);

        statCard3Layout_b->addWidget(label_enmer_text);


        statsLayout_b->addWidget(statCard3_b);

        statCard4_b = new QFrame(statsFrame_b);
        statCard4_b->setObjectName("statCard4_b");
        statCard4_b->setMinimumSize(QSize(120, 68));
        statCard4_b->setFrameShape(QFrame::Shape::Box);
        statCard4_b->setFrameShadow(QFrame::Shadow::Raised);
        statCard4Layout_b = new QVBoxLayout(statCard4_b);
        statCard4Layout_b->setSpacing(4);
        statCard4Layout_b->setObjectName("statCard4Layout_b");
        statCard4Layout_b->setContentsMargins(10, 10, 10, 10);
        label_maintenance_count = new QLabel(statCard4_b);
        label_maintenance_count->setObjectName("label_maintenance_count");
        label_maintenance_count->setAlignment(Qt::AlignmentFlag::AlignCenter);

        statCard4Layout_b->addWidget(label_maintenance_count);

        label_maintenance_text = new QLabel(statCard4_b);
        label_maintenance_text->setObjectName("label_maintenance_text");
        label_maintenance_text->setAlignment(Qt::AlignmentFlag::AlignCenter);

        statCard4Layout_b->addWidget(label_maintenance_text);


        statsLayout_b->addWidget(statCard4_b);

        horizontalSpacer_stats_b = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        statsLayout_b->addItem(horizontalSpacer_stats_b);

        pushButton_exporter_b = new QPushButton(statsFrame_b);
        pushButton_exporter_b->setObjectName("pushButton_exporter_b");
        pushButton_exporter_b->setMinimumSize(QSize(130, 0));

        statsLayout_b->addWidget(pushButton_exporter_b);

        pushButton_statistiques_b = new QPushButton(statsFrame_b);
        pushButton_statistiques_b->setObjectName("pushButton_statistiques_b");
        pushButton_statistiques_b->setMinimumSize(QSize(130, 0));

        statsLayout_b->addWidget(pushButton_statistiques_b);


        centerPanelLayout_b->addWidget(statsFrame_b);


        mainContentLayout_b->addWidget(centerPanel_b);

        mainContentLayout_b->setStretch(0, 1);
        mainContentLayout_b->setStretch(1, 3);

        verticalLayout_main_b->addLayout(mainContentLayout_b);

        stackedWidget->addWidget(page_bateaux);
        page_pecheurs = new QWidget();
        page_pecheurs->setObjectName("page_pecheurs");
        verticalLayout_main_p = new QVBoxLayout(page_pecheurs);
        verticalLayout_main_p->setSpacing(0);
        verticalLayout_main_p->setObjectName("verticalLayout_main_p");
        verticalLayout_main_p->setContentsMargins(0, 0, 0, 0);
        headerFrame_p = new QFrame(page_pecheurs);
        headerFrame_p->setObjectName("headerFrame_p");
        headerFrame_p->setMinimumSize(QSize(0, 64));
        headerFrame_p->setMaximumSize(QSize(16777215, 64));
        headerFrame_p->setFrameShape(QFrame::Shape::NoFrame);
        headerLayout_p = new QHBoxLayout(headerFrame_p);
        headerLayout_p->setSpacing(14);
        headerLayout_p->setObjectName("headerLayout_p");
        headerLayout_p->setContentsMargins(20, 8, 16, 8);
        label_logo_p = new QLabel(headerFrame_p);
        label_logo_p->setObjectName("label_logo_p");
        label_logo_p->setMinimumSize(QSize(48, 48));
        label_logo_p->setMaximumSize(QSize(48, 48));
        label_logo_p->setAlignment(Qt::AlignmentFlag::AlignCenter);

        headerLayout_p->addWidget(label_logo_p);

        titleLayout_p = new QVBoxLayout();
        titleLayout_p->setSpacing(2);
        titleLayout_p->setObjectName("titleLayout_p");
        label_title_p = new QLabel(headerFrame_p);
        label_title_p->setObjectName("label_title_p");

        titleLayout_p->addWidget(label_title_p);

        label_subtitle_p = new QLabel(headerFrame_p);
        label_subtitle_p->setObjectName("label_subtitle_p");

        titleLayout_p->addWidget(label_subtitle_p);


        headerLayout_p->addLayout(titleLayout_p);

        headerSpacer_p = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        headerLayout_p->addItem(headerSpacer_p);

        pushButton_weather_alert_p = new QPushButton(headerFrame_p);
        pushButton_weather_alert_p->setObjectName("pushButton_weather_alert_p");

        headerLayout_p->addWidget(pushButton_weather_alert_p);

        pushButton_enroll_face_p = new QPushButton(headerFrame_p);
        pushButton_enroll_face_p->setObjectName("pushButton_enroll_face_p");

        headerLayout_p->addWidget(pushButton_enroll_face_p);

        pushButton_face_auth_p = new QPushButton(headerFrame_p);
        pushButton_face_auth_p->setObjectName("pushButton_face_auth_p");

        headerLayout_p->addWidget(pushButton_face_auth_p);

        pushButton_arduino_scenario_p = new QPushButton(headerFrame_p);
        pushButton_arduino_scenario_p->setObjectName("pushButton_arduino_scenario_p");

        headerLayout_p->addWidget(pushButton_arduino_scenario_p);

        pushButton_fullscreen_p = new QPushButton(headerFrame_p);
        pushButton_fullscreen_p->setObjectName("pushButton_fullscreen_p");
        pushButton_fullscreen_p->setMinimumSize(QSize(38, 38));
        pushButton_fullscreen_p->setMaximumSize(QSize(38, 38));

        headerLayout_p->addWidget(pushButton_fullscreen_p);

        userInfoLayout_p = new QVBoxLayout();
        userInfoLayout_p->setSpacing(3);
        userInfoLayout_p->setObjectName("userInfoLayout_p");
        label_user_info_p = new QLabel(headerFrame_p);
        label_user_info_p->setObjectName("label_user_info_p");
        label_user_info_p->setAlignment(Qt::AlignmentFlag::AlignRight|Qt::AlignmentFlag::AlignTrailing|Qt::AlignmentFlag::AlignVCenter);

        userInfoLayout_p->addWidget(label_user_info_p);

        label_date_info_p = new QLabel(headerFrame_p);
        label_date_info_p->setObjectName("label_date_info_p");
        label_date_info_p->setAlignment(Qt::AlignmentFlag::AlignRight|Qt::AlignmentFlag::AlignTrailing|Qt::AlignmentFlag::AlignVCenter);

        userInfoLayout_p->addWidget(label_date_info_p);


        headerLayout_p->addLayout(userInfoLayout_p);


        verticalLayout_main_p->addWidget(headerFrame_p);

        navFrame_p = new QFrame(page_pecheurs);
        navFrame_p->setObjectName("navFrame_p");
        navFrame_p->setMinimumSize(QSize(0, 52));
        navFrame_p->setMaximumSize(QSize(16777215, 52));
        navFrame_p->setFrameShape(QFrame::Shape::NoFrame);
        navLayout_p = new QHBoxLayout(navFrame_p);
        navLayout_p->setSpacing(6);
        navLayout_p->setObjectName("navLayout_p");
        navLayout_p->setContentsMargins(16, 8, 16, 8);
        pushButton_nav_bateaux_p = new QPushButton(navFrame_p);
        pushButton_nav_bateaux_p->setObjectName("pushButton_nav_bateaux_p");
        pushButton_nav_bateaux_p->setCheckable(true);

        navLayout_p->addWidget(pushButton_nav_bateaux_p);

        pushButton_nav_pecheurs_p = new QPushButton(navFrame_p);
        pushButton_nav_pecheurs_p->setObjectName("pushButton_nav_pecheurs_p");
        pushButton_nav_pecheurs_p->setCheckable(true);
        pushButton_nav_pecheurs_p->setChecked(true);

        navLayout_p->addWidget(pushButton_nav_pecheurs_p);

        pushButton_nav_factures_p = new QPushButton(navFrame_p);
        pushButton_nav_factures_p->setObjectName("pushButton_nav_factures_p");
        pushButton_nav_factures_p->setCheckable(true);

        navLayout_p->addWidget(pushButton_nav_factures_p);

        pushButton_nav_captures_p = new QPushButton(navFrame_p);
        pushButton_nav_captures_p->setObjectName("pushButton_nav_captures_p");
        pushButton_nav_captures_p->setCheckable(true);

        navLayout_p->addWidget(pushButton_nav_captures_p);

        pushButton_nav_employes_p = new QPushButton(navFrame_p);
        pushButton_nav_employes_p->setObjectName("pushButton_nav_employes_p");
        pushButton_nav_employes_p->setCheckable(true);

        navLayout_p->addWidget(pushButton_nav_employes_p);

        pushButton_nav_parkings_p = new QPushButton(navFrame_p);
        pushButton_nav_parkings_p->setObjectName("pushButton_nav_parkings_p");
        pushButton_nav_parkings_p->setCheckable(true);

        navLayout_p->addWidget(pushButton_nav_parkings_p);

        navSpacer_p = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        navLayout_p->addItem(navSpacer_p);


        verticalLayout_main_p->addWidget(navFrame_p);

        mainContentLayout_p = new QHBoxLayout();
        mainContentLayout_p->setSpacing(12);
        mainContentLayout_p->setObjectName("mainContentLayout_p");
        mainContentLayout_p->setContentsMargins(12, 12, 12, 8);
        leftPanel_p = new QFrame(page_pecheurs);
        leftPanel_p->setObjectName("leftPanel_p");
        leftPanel_p->setMinimumSize(QSize(300, 0));
        leftPanel_p->setMaximumSize(QSize(380, 16777215));
        leftPanel_p->setFrameShape(QFrame::Shape::NoFrame);
        leftPanelLayout_p = new QVBoxLayout(leftPanel_p);
        leftPanelLayout_p->setSpacing(0);
        leftPanelLayout_p->setObjectName("leftPanelLayout_p");
        leftPanelLayout_p->setContentsMargins(0, 0, 0, 0);
        groupBox_ajout_p = new QGroupBox(leftPanel_p);
        groupBox_ajout_p->setObjectName("groupBox_ajout_p");
        ajoutLayout_p = new QVBoxLayout(groupBox_ajout_p);
        ajoutLayout_p->setSpacing(6);
        ajoutLayout_p->setObjectName("ajoutLayout_p");
        ajoutLayout_p->setContentsMargins(14, 14, 14, 14);
        label_nom_ajout_p = new QLabel(groupBox_ajout_p);
        label_nom_ajout_p->setObjectName("label_nom_ajout_p");

        ajoutLayout_p->addWidget(label_nom_ajout_p);

        lineEdit_nom_ajout_p = new QLineEdit(groupBox_ajout_p);
        lineEdit_nom_ajout_p->setObjectName("lineEdit_nom_ajout_p");

        ajoutLayout_p->addWidget(lineEdit_nom_ajout_p);

        label_prenom_ajout_p = new QLabel(groupBox_ajout_p);
        label_prenom_ajout_p->setObjectName("label_prenom_ajout_p");

        ajoutLayout_p->addWidget(label_prenom_ajout_p);

        lineEdit_prenom_ajout_p = new QLineEdit(groupBox_ajout_p);
        lineEdit_prenom_ajout_p->setObjectName("lineEdit_prenom_ajout_p");

        ajoutLayout_p->addWidget(lineEdit_prenom_ajout_p);

        label_cin_ajout_p = new QLabel(groupBox_ajout_p);
        label_cin_ajout_p->setObjectName("label_cin_ajout_p");

        ajoutLayout_p->addWidget(label_cin_ajout_p);

        lineEdit_cin_ajout_p = new QLineEdit(groupBox_ajout_p);
        lineEdit_cin_ajout_p->setObjectName("lineEdit_cin_ajout_p");

        ajoutLayout_p->addWidget(lineEdit_cin_ajout_p);

        label_telephone_ajout_p = new QLabel(groupBox_ajout_p);
        label_telephone_ajout_p->setObjectName("label_telephone_ajout_p");

        ajoutLayout_p->addWidget(label_telephone_ajout_p);

        lineEdit_telephone_ajout_p = new QLineEdit(groupBox_ajout_p);
        lineEdit_telephone_ajout_p->setObjectName("lineEdit_telephone_ajout_p");

        ajoutLayout_p->addWidget(lineEdit_telephone_ajout_p);

        label_licence_ajout_p = new QLabel(groupBox_ajout_p);
        label_licence_ajout_p->setObjectName("label_licence_ajout_p");

        ajoutLayout_p->addWidget(label_licence_ajout_p);

        lineEdit_licence_ajout_p = new QLineEdit(groupBox_ajout_p);
        lineEdit_licence_ajout_p->setObjectName("lineEdit_licence_ajout_p");

        ajoutLayout_p->addWidget(lineEdit_licence_ajout_p);

        label_expiration_ajout_p = new QLabel(groupBox_ajout_p);
        label_expiration_ajout_p->setObjectName("label_expiration_ajout_p");

        ajoutLayout_p->addWidget(label_expiration_ajout_p);

        dateEdit_expiration_ajout_p = new QDateEdit(groupBox_ajout_p);
        dateEdit_expiration_ajout_p->setObjectName("dateEdit_expiration_ajout_p");
        dateEdit_expiration_ajout_p->setCalendarPopup(true);

        ajoutLayout_p->addWidget(dateEdit_expiration_ajout_p);

        label_statut_ajout_p = new QLabel(groupBox_ajout_p);
        label_statut_ajout_p->setObjectName("label_statut_ajout_p");

        ajoutLayout_p->addWidget(label_statut_ajout_p);

        comboBox_statut_ajout_p = new QComboBox(groupBox_ajout_p);
        comboBox_statut_ajout_p->addItem(QString());
        comboBox_statut_ajout_p->addItem(QString());
        comboBox_statut_ajout_p->setObjectName("comboBox_statut_ajout_p");

        ajoutLayout_p->addWidget(comboBox_statut_ajout_p);

        verticalSpacer_ajout_p = new QSpacerItem(20, 40, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);

        ajoutLayout_p->addItem(verticalSpacer_ajout_p);

        pushButton_ajouter_p = new QPushButton(groupBox_ajout_p);
        pushButton_ajouter_p->setObjectName("pushButton_ajouter_p");

        ajoutLayout_p->addWidget(pushButton_ajouter_p);

        pushButton_renouveler_p = new QPushButton(groupBox_ajout_p);
        pushButton_renouveler_p->setObjectName("pushButton_renouveler_p");
        pushButton_renouveler_p->setVisible(false);

        ajoutLayout_p->addWidget(pushButton_renouveler_p);

        pushButton_supprimer_p = new QPushButton(groupBox_ajout_p);
        pushButton_supprimer_p->setObjectName("pushButton_supprimer_p");
        pushButton_supprimer_p->setVisible(false);

        ajoutLayout_p->addWidget(pushButton_supprimer_p);

        pushButton_modifier_p = new QPushButton(groupBox_ajout_p);
        pushButton_modifier_p->setObjectName("pushButton_modifier_p");
        pushButton_modifier_p->setVisible(false);

        ajoutLayout_p->addWidget(pushButton_modifier_p);


        leftPanelLayout_p->addWidget(groupBox_ajout_p);


        mainContentLayout_p->addWidget(leftPanel_p);

        centerPanel_p = new QFrame(page_pecheurs);
        centerPanel_p->setObjectName("centerPanel_p");
        centerPanel_p->setFrameShape(QFrame::Shape::NoFrame);
        centerPanelLayout_p = new QVBoxLayout(centerPanel_p);
        centerPanelLayout_p->setSpacing(10);
        centerPanelLayout_p->setObjectName("centerPanelLayout_p");
        centerPanelLayout_p->setContentsMargins(0, 0, 0, 0);
        searchFrame_p = new QFrame(centerPanel_p);
        searchFrame_p->setObjectName("searchFrame_p");
        searchFrame_p->setMaximumSize(QSize(16777215, 46));
        searchFrame_p->setFrameShape(QFrame::Shape::NoFrame);
        searchLayout_p = new QHBoxLayout(searchFrame_p);
        searchLayout_p->setSpacing(8);
        searchLayout_p->setObjectName("searchLayout_p");
        searchLayout_p->setContentsMargins(0, 0, 0, 0);
        lineEdit_recherche_p = new QLineEdit(searchFrame_p);
        lineEdit_recherche_p->setObjectName("lineEdit_recherche_p");

        searchLayout_p->addWidget(lineEdit_recherche_p);

        comboBox_tri_p = new QComboBox(searchFrame_p);
        comboBox_tri_p->addItem(QString());
        comboBox_tri_p->addItem(QString());
        comboBox_tri_p->addItem(QString());
        comboBox_tri_p->addItem(QString());
        comboBox_tri_p->addItem(QString());
        comboBox_tri_p->setObjectName("comboBox_tri_p");
        comboBox_tri_p->setMinimumSize(QSize(200, 0));

        searchLayout_p->addWidget(comboBox_tri_p);

        pushButton_reset_filtres_p = new QPushButton(searchFrame_p);
        pushButton_reset_filtres_p->setObjectName("pushButton_reset_filtres_p");
        pushButton_reset_filtres_p->setMinimumSize(QSize(38, 38));
        pushButton_reset_filtres_p->setMaximumSize(QSize(38, 38));

        searchLayout_p->addWidget(pushButton_reset_filtres_p);


        centerPanelLayout_p->addWidget(searchFrame_p);

        groupBox_liste_p = new QGroupBox(centerPanel_p);
        groupBox_liste_p->setObjectName("groupBox_liste_p");
        listeLayout_p = new QVBoxLayout(groupBox_liste_p);
        listeLayout_p->setSpacing(0);
        listeLayout_p->setObjectName("listeLayout_p");
        listeLayout_p->setContentsMargins(10, 10, 10, 10);
        tableWidget_pecheurs = new QTableWidget(groupBox_liste_p);
        if (tableWidget_pecheurs->columnCount() < 9)
            tableWidget_pecheurs->setColumnCount(9);
        QTableWidgetItem *__qtablewidgetitem16 = new QTableWidgetItem();
        tableWidget_pecheurs->setHorizontalHeaderItem(0, __qtablewidgetitem16);
        QTableWidgetItem *__qtablewidgetitem17 = new QTableWidgetItem();
        tableWidget_pecheurs->setHorizontalHeaderItem(1, __qtablewidgetitem17);
        QTableWidgetItem *__qtablewidgetitem18 = new QTableWidgetItem();
        tableWidget_pecheurs->setHorizontalHeaderItem(2, __qtablewidgetitem18);
        QTableWidgetItem *__qtablewidgetitem19 = new QTableWidgetItem();
        tableWidget_pecheurs->setHorizontalHeaderItem(3, __qtablewidgetitem19);
        QTableWidgetItem *__qtablewidgetitem20 = new QTableWidgetItem();
        tableWidget_pecheurs->setHorizontalHeaderItem(4, __qtablewidgetitem20);
        QTableWidgetItem *__qtablewidgetitem21 = new QTableWidgetItem();
        tableWidget_pecheurs->setHorizontalHeaderItem(5, __qtablewidgetitem21);
        QTableWidgetItem *__qtablewidgetitem22 = new QTableWidgetItem();
        tableWidget_pecheurs->setHorizontalHeaderItem(6, __qtablewidgetitem22);
        QTableWidgetItem *__qtablewidgetitem23 = new QTableWidgetItem();
        tableWidget_pecheurs->setHorizontalHeaderItem(7, __qtablewidgetitem23);
        QTableWidgetItem *__qtablewidgetitem24 = new QTableWidgetItem();
        tableWidget_pecheurs->setHorizontalHeaderItem(8, __qtablewidgetitem24);
        tableWidget_pecheurs->setObjectName("tableWidget_pecheurs");
        tableWidget_pecheurs->setAlternatingRowColors(true);
        tableWidget_pecheurs->setSelectionMode(QAbstractItemView::SelectionMode::SingleSelection);
        tableWidget_pecheurs->setSelectionBehavior(QAbstractItemView::SelectionBehavior::SelectRows);
        tableWidget_pecheurs->setShowGrid(true);
        tableWidget_pecheurs->setRowCount(0);
        tableWidget_pecheurs->setColumnCount(9);
        tableWidget_pecheurs->horizontalHeader()->setStretchLastSection(true);

        listeLayout_p->addWidget(tableWidget_pecheurs);


        centerPanelLayout_p->addWidget(groupBox_liste_p);

        statsFrame_p = new QFrame(centerPanel_p);
        statsFrame_p->setObjectName("statsFrame_p");
        statsFrame_p->setMinimumSize(QSize(0, 72));
        statsFrame_p->setMaximumSize(QSize(16777215, 80));
        statsFrame_p->setFrameShape(QFrame::Shape::NoFrame);
        statsLayout_p = new QHBoxLayout(statsFrame_p);
        statsLayout_p->setSpacing(8);
        statsLayout_p->setObjectName("statsLayout_p");
        statsLayout_p->setContentsMargins(0, 0, 0, 0);
        statCard1_p = new QFrame(statsFrame_p);
        statCard1_p->setObjectName("statCard1_p");
        statCard1_p->setMinimumSize(QSize(110, 68));
        statCard1_p->setFrameShape(QFrame::Shape::Box);
        statCard1_p->setFrameShadow(QFrame::Shadow::Raised);
        statCard1Layout_p = new QVBoxLayout(statCard1_p);
        statCard1Layout_p->setSpacing(4);
        statCard1Layout_p->setObjectName("statCard1Layout_p");
        statCard1Layout_p->setContentsMargins(10, 10, 10, 10);
        label_total_count_p = new QLabel(statCard1_p);
        label_total_count_p->setObjectName("label_total_count_p");
        label_total_count_p->setAlignment(Qt::AlignmentFlag::AlignCenter);

        statCard1Layout_p->addWidget(label_total_count_p);

        label_total_text_p = new QLabel(statCard1_p);
        label_total_text_p->setObjectName("label_total_text_p");
        label_total_text_p->setAlignment(Qt::AlignmentFlag::AlignCenter);

        statCard1Layout_p->addWidget(label_total_text_p);


        statsLayout_p->addWidget(statCard1_p);

        statCard2_p = new QFrame(statsFrame_p);
        statCard2_p->setObjectName("statCard2_p");
        statCard2_p->setMinimumSize(QSize(110, 68));
        statCard2_p->setFrameShape(QFrame::Shape::Box);
        statCard2_p->setFrameShadow(QFrame::Shadow::Raised);
        statCard2Layout_p = new QVBoxLayout(statCard2_p);
        statCard2Layout_p->setSpacing(4);
        statCard2Layout_p->setObjectName("statCard2Layout_p");
        statCard2Layout_p->setContentsMargins(10, 10, 10, 10);
        label_actifs_count_p = new QLabel(statCard2_p);
        label_actifs_count_p->setObjectName("label_actifs_count_p");
        label_actifs_count_p->setAlignment(Qt::AlignmentFlag::AlignCenter);

        statCard2Layout_p->addWidget(label_actifs_count_p);

        label_actifs_text_p = new QLabel(statCard2_p);
        label_actifs_text_p->setObjectName("label_actifs_text_p");
        label_actifs_text_p->setAlignment(Qt::AlignmentFlag::AlignCenter);

        statCard2Layout_p->addWidget(label_actifs_text_p);


        statsLayout_p->addWidget(statCard2_p);

        statCard3_p = new QFrame(statsFrame_p);
        statCard3_p->setObjectName("statCard3_p");
        statCard3_p->setMinimumSize(QSize(120, 68));
        statCard3_p->setFrameShape(QFrame::Shape::Box);
        statCard3_p->setFrameShadow(QFrame::Shadow::Raised);
        statCard3Layout_p = new QVBoxLayout(statCard3_p);
        statCard3Layout_p->setSpacing(4);
        statCard3Layout_p->setObjectName("statCard3Layout_p");
        statCard3Layout_p->setContentsMargins(10, 10, 10, 10);
        label_expire_count_p = new QLabel(statCard3_p);
        label_expire_count_p->setObjectName("label_expire_count_p");
        label_expire_count_p->setAlignment(Qt::AlignmentFlag::AlignCenter);

        statCard3Layout_p->addWidget(label_expire_count_p);

        label_expire_text_p = new QLabel(statCard3_p);
        label_expire_text_p->setObjectName("label_expire_text_p");
        label_expire_text_p->setAlignment(Qt::AlignmentFlag::AlignCenter);

        statCard3Layout_p->addWidget(label_expire_text_p);


        statsLayout_p->addWidget(statCard3_p);

        statCard4_p = new QFrame(statsFrame_p);
        statCard4_p->setObjectName("statCard4_p");
        statCard4_p->setMinimumSize(QSize(110, 68));
        statCard4_p->setFrameShape(QFrame::Shape::Box);
        statCard4_p->setFrameShadow(QFrame::Shadow::Raised);
        statCard4Layout_p = new QVBoxLayout(statCard4_p);
        statCard4Layout_p->setSpacing(4);
        statCard4Layout_p->setObjectName("statCard4Layout_p");
        statCard4Layout_p->setContentsMargins(10, 10, 10, 10);
        label_expired_count_p = new QLabel(statCard4_p);
        label_expired_count_p->setObjectName("label_expired_count_p");
        label_expired_count_p->setAlignment(Qt::AlignmentFlag::AlignCenter);

        statCard4Layout_p->addWidget(label_expired_count_p);

        label_expired_text_p = new QLabel(statCard4_p);
        label_expired_text_p->setObjectName("label_expired_text_p");
        label_expired_text_p->setAlignment(Qt::AlignmentFlag::AlignCenter);

        statCard4Layout_p->addWidget(label_expired_text_p);


        statsLayout_p->addWidget(statCard4_p);

        horizontalSpacer_stats_p = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        statsLayout_p->addItem(horizontalSpacer_stats_p);

        pushButton_exporter_p = new QPushButton(statsFrame_p);
        pushButton_exporter_p->setObjectName("pushButton_exporter_p");
        pushButton_exporter_p->setMinimumSize(QSize(130, 0));

        statsLayout_p->addWidget(pushButton_exporter_p);

        pushButton_statistiques_p = new QPushButton(statsFrame_p);
        pushButton_statistiques_p->setObjectName("pushButton_statistiques_p");
        pushButton_statistiques_p->setMinimumSize(QSize(130, 0));

        statsLayout_p->addWidget(pushButton_statistiques_p);


        centerPanelLayout_p->addWidget(statsFrame_p);


        mainContentLayout_p->addWidget(centerPanel_p);

        mainContentLayout_p->setStretch(0, 1);
        mainContentLayout_p->setStretch(1, 3);

        verticalLayout_main_p->addLayout(mainContentLayout_p);

        stackedWidget->addWidget(page_pecheurs);
        page_quais = new QWidget();
        page_quais->setObjectName("page_quais");
        verticalLayout_main_q = new QVBoxLayout(page_quais);
        verticalLayout_main_q->setSpacing(0);
        verticalLayout_main_q->setObjectName("verticalLayout_main_q");
        verticalLayout_main_q->setContentsMargins(0, 0, 0, 0);
        headerFrame_q = new QFrame(page_quais);
        headerFrame_q->setObjectName("headerFrame_q");
        headerFrame_q->setMinimumSize(QSize(0, 72));
        headerFrame_q->setMaximumSize(QSize(16777215, 72));
        headerFrame_q->setFrameShape(QFrame::Shape::NoFrame);
        headerLayout_q = new QHBoxLayout(headerFrame_q);
        headerLayout_q->setSpacing(14);
        headerLayout_q->setObjectName("headerLayout_q");
        headerLayout_q->setContentsMargins(20, 0, 16, 0);
        label_logo_q = new QLabel(headerFrame_q);
        label_logo_q->setObjectName("label_logo_q");
        label_logo_q->setMinimumSize(QSize(48, 48));
        label_logo_q->setMaximumSize(QSize(48, 48));
        label_logo_q->setAlignment(Qt::AlignmentFlag::AlignCenter);

        headerLayout_q->addWidget(label_logo_q);

        titleLayout_q = new QVBoxLayout();
        titleLayout_q->setSpacing(2);
        titleLayout_q->setObjectName("titleLayout_q");
        label_title_q = new QLabel(headerFrame_q);
        label_title_q->setObjectName("label_title_q");

        titleLayout_q->addWidget(label_title_q);

        label_subtitle_q = new QLabel(headerFrame_q);
        label_subtitle_q->setObjectName("label_subtitle_q");

        titleLayout_q->addWidget(label_subtitle_q);


        headerLayout_q->addLayout(titleLayout_q);

        headerSpacer_q = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        headerLayout_q->addItem(headerSpacer_q);

        pushButton_fullscreen_q = new QPushButton(headerFrame_q);
        pushButton_fullscreen_q->setObjectName("pushButton_fullscreen_q");
        pushButton_fullscreen_q->setMinimumSize(QSize(38, 38));
        pushButton_fullscreen_q->setMaximumSize(QSize(38, 38));

        headerLayout_q->addWidget(pushButton_fullscreen_q);

        userInfoLayout_q = new QVBoxLayout();
        userInfoLayout_q->setSpacing(3);
        userInfoLayout_q->setObjectName("userInfoLayout_q");
        label_user_info_q = new QLabel(headerFrame_q);
        label_user_info_q->setObjectName("label_user_info_q");
        label_user_info_q->setAlignment(Qt::AlignmentFlag::AlignRight|Qt::AlignmentFlag::AlignTrailing|Qt::AlignmentFlag::AlignVCenter);

        userInfoLayout_q->addWidget(label_user_info_q);

        label_date_info_q = new QLabel(headerFrame_q);
        label_date_info_q->setObjectName("label_date_info_q");
        label_date_info_q->setAlignment(Qt::AlignmentFlag::AlignRight|Qt::AlignmentFlag::AlignTrailing|Qt::AlignmentFlag::AlignVCenter);

        userInfoLayout_q->addWidget(label_date_info_q);


        headerLayout_q->addLayout(userInfoLayout_q);


        verticalLayout_main_q->addWidget(headerFrame_q);

        navFrame_q = new QFrame(page_quais);
        navFrame_q->setObjectName("navFrame_q");
        navFrame_q->setMinimumSize(QSize(0, 56));
        navFrame_q->setMaximumSize(QSize(16777215, 56));
        navFrame_q->setFrameShape(QFrame::Shape::NoFrame);
        navLayout_q = new QHBoxLayout(navFrame_q);
        navLayout_q->setSpacing(6);
        navLayout_q->setObjectName("navLayout_q");
        navLayout_q->setContentsMargins(16, 8, 16, 8);
        pushButton_nav_bateaux_q = new QPushButton(navFrame_q);
        pushButton_nav_bateaux_q->setObjectName("pushButton_nav_bateaux_q");
        pushButton_nav_bateaux_q->setMinimumSize(QSize(0, 38));
        pushButton_nav_bateaux_q->setCheckable(true);

        navLayout_q->addWidget(pushButton_nav_bateaux_q);

        pushButton_nav_pecheurs_q = new QPushButton(navFrame_q);
        pushButton_nav_pecheurs_q->setObjectName("pushButton_nav_pecheurs_q");
        pushButton_nav_pecheurs_q->setMinimumSize(QSize(0, 38));
        pushButton_nav_pecheurs_q->setCheckable(true);

        navLayout_q->addWidget(pushButton_nav_pecheurs_q);

        pushButton_nav_factures_q = new QPushButton(navFrame_q);
        pushButton_nav_factures_q->setObjectName("pushButton_nav_factures_q");
        pushButton_nav_factures_q->setMinimumSize(QSize(0, 38));
        pushButton_nav_factures_q->setCheckable(true);

        navLayout_q->addWidget(pushButton_nav_factures_q);

        pushButton_nav_captures_q = new QPushButton(navFrame_q);
        pushButton_nav_captures_q->setObjectName("pushButton_nav_captures_q");
        pushButton_nav_captures_q->setMinimumSize(QSize(0, 38));
        pushButton_nav_captures_q->setCheckable(true);

        navLayout_q->addWidget(pushButton_nav_captures_q);

        pushButton_nav_employes_q = new QPushButton(navFrame_q);
        pushButton_nav_employes_q->setObjectName("pushButton_nav_employes_q");
        pushButton_nav_employes_q->setMinimumSize(QSize(0, 38));
        pushButton_nav_employes_q->setCheckable(true);

        navLayout_q->addWidget(pushButton_nav_employes_q);

        pushButton_nav_parkings_q = new QPushButton(navFrame_q);
        pushButton_nav_parkings_q->setObjectName("pushButton_nav_parkings_q");
        pushButton_nav_parkings_q->setMinimumSize(QSize(0, 38));
        pushButton_nav_parkings_q->setCheckable(true);
        pushButton_nav_parkings_q->setChecked(true);

        navLayout_q->addWidget(pushButton_nav_parkings_q);

        navSpacer_q = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        navLayout_q->addItem(navSpacer_q);


        verticalLayout_main_q->addWidget(navFrame_q);

        mainContentLayout_q = new QHBoxLayout();
        mainContentLayout_q->setSpacing(12);
        mainContentLayout_q->setObjectName("mainContentLayout_q");
        mainContentLayout_q->setContentsMargins(14, 14, 14, 10);
        leftPanel_q = new QFrame(page_quais);
        leftPanel_q->setObjectName("leftPanel_q");
        leftPanel_q->setMinimumSize(QSize(260, 0));
        leftPanel_q->setMaximumSize(QSize(300, 16777215));
        leftPanel_q->setFrameShape(QFrame::Shape::NoFrame);
        leftPanelLayout_q = new QVBoxLayout(leftPanel_q);
        leftPanelLayout_q->setSpacing(0);
        leftPanelLayout_q->setObjectName("leftPanelLayout_q");
        leftPanelLayout_q->setContentsMargins(0, 0, 0, 0);
        groupBox_ajout_q = new QGroupBox(leftPanel_q);
        groupBox_ajout_q->setObjectName("groupBox_ajout_q");
        ajoutLayout_q = new QVBoxLayout(groupBox_ajout_q);
        ajoutLayout_q->setSpacing(6);
        ajoutLayout_q->setObjectName("ajoutLayout_q");
        ajoutLayout_q->setContentsMargins(14, 14, 14, 14);
        label_numero = new QLabel(groupBox_ajout_q);
        label_numero->setObjectName("label_numero");

        ajoutLayout_q->addWidget(label_numero);

        lineEdit_numero = new QLineEdit(groupBox_ajout_q);
        lineEdit_numero->setObjectName("lineEdit_numero");

        ajoutLayout_q->addWidget(lineEdit_numero);

        label_capacite = new QLabel(groupBox_ajout_q);
        label_capacite->setObjectName("label_capacite");

        ajoutLayout_q->addWidget(label_capacite);

        spinBox_capacite = new QSpinBox(groupBox_ajout_q);
        spinBox_capacite->setObjectName("spinBox_capacite");
        spinBox_capacite->setMaximum(100000);

        ajoutLayout_q->addWidget(spinBox_capacite);

        label_zone = new QLabel(groupBox_ajout_q);
        label_zone->setObjectName("label_zone");

        ajoutLayout_q->addWidget(label_zone);

        lineEdit_zone = new QLineEdit(groupBox_ajout_q);
        lineEdit_zone->setObjectName("lineEdit_zone");

        ajoutLayout_q->addWidget(lineEdit_zone);

        label_statut = new QLabel(groupBox_ajout_q);
        label_statut->setObjectName("label_statut");

        ajoutLayout_q->addWidget(label_statut);

        comboBox_statut = new QComboBox(groupBox_ajout_q);
        comboBox_statut->addItem(QString());
        comboBox_statut->addItem(QString());
        comboBox_statut->addItem(QString());
        comboBox_statut->setObjectName("comboBox_statut");

        ajoutLayout_q->addWidget(comboBox_statut);

        verticalSpacer_ajout_q = new QSpacerItem(20, 12, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);

        ajoutLayout_q->addItem(verticalSpacer_ajout_q);

        pushButton_ajouter_q = new QPushButton(groupBox_ajout_q);
        pushButton_ajouter_q->setObjectName("pushButton_ajouter_q");
        pushButton_ajouter_q->setMinimumSize(QSize(0, 40));

        ajoutLayout_q->addWidget(pushButton_ajouter_q);

        pushButton_modifier_q = new QPushButton(groupBox_ajout_q);
        pushButton_modifier_q->setObjectName("pushButton_modifier_q");
        pushButton_modifier_q->setEnabled(false);
        pushButton_modifier_q->setMinimumSize(QSize(0, 40));
        pushButton_modifier_q->setVisible(false);

        ajoutLayout_q->addWidget(pushButton_modifier_q);

        pushButton_supprimer_q = new QPushButton(groupBox_ajout_q);
        pushButton_supprimer_q->setObjectName("pushButton_supprimer_q");
        pushButton_supprimer_q->setEnabled(false);
        pushButton_supprimer_q->setMinimumSize(QSize(0, 38));
        pushButton_supprimer_q->setVisible(false);

        ajoutLayout_q->addWidget(pushButton_supprimer_q);

        pushButton_annuler_q = new QPushButton(groupBox_ajout_q);
        pushButton_annuler_q->setObjectName("pushButton_annuler_q");
        pushButton_annuler_q->setMinimumSize(QSize(0, 36));
        pushButton_annuler_q->setVisible(false);

        ajoutLayout_q->addWidget(pushButton_annuler_q);


        leftPanelLayout_q->addWidget(groupBox_ajout_q);


        mainContentLayout_q->addWidget(leftPanel_q);

        centerPanel_q = new QFrame(page_quais);
        centerPanel_q->setObjectName("centerPanel_q");
        centerPanel_q->setFrameShape(QFrame::Shape::NoFrame);
        centerPanelLayout_q = new QVBoxLayout(centerPanel_q);
        centerPanelLayout_q->setSpacing(10);
        centerPanelLayout_q->setObjectName("centerPanelLayout_q");
        centerPanelLayout_q->setContentsMargins(0, 0, 0, 0);
        searchFrame_q = new QFrame(centerPanel_q);
        searchFrame_q->setObjectName("searchFrame_q");
        searchFrame_q->setMaximumSize(QSize(16777215, 46));
        searchFrame_q->setFrameShape(QFrame::Shape::NoFrame);
        searchLayout_q = new QHBoxLayout(searchFrame_q);
        searchLayout_q->setSpacing(8);
        searchLayout_q->setObjectName("searchLayout_q");
        searchLayout_q->setContentsMargins(0, 0, 0, 0);
        lineEdit_recherche_q = new QLineEdit(searchFrame_q);
        lineEdit_recherche_q->setObjectName("lineEdit_recherche_q");
        lineEdit_recherche_q->setMinimumSize(QSize(0, 38));

        searchLayout_q->addWidget(lineEdit_recherche_q);

        comboBox_tri_q = new QComboBox(searchFrame_q);
        comboBox_tri_q->addItem(QString());
        comboBox_tri_q->addItem(QString());
        comboBox_tri_q->addItem(QString());
        comboBox_tri_q->addItem(QString());
        comboBox_tri_q->setObjectName("comboBox_tri_q");
        comboBox_tri_q->setMinimumSize(QSize(200, 38));

        searchLayout_q->addWidget(comboBox_tri_q);

        pushButton_rafraichir = new QPushButton(searchFrame_q);
        pushButton_rafraichir->setObjectName("pushButton_rafraichir");
        pushButton_rafraichir->setMinimumSize(QSize(38, 38));
        pushButton_rafraichir->setMaximumSize(QSize(38, 38));

        searchLayout_q->addWidget(pushButton_rafraichir);


        centerPanelLayout_q->addWidget(searchFrame_q);

        groupBox_liste_q = new QGroupBox(centerPanel_q);
        groupBox_liste_q->setObjectName("groupBox_liste_q");
        listeLayout_q = new QVBoxLayout(groupBox_liste_q);
        listeLayout_q->setSpacing(0);
        listeLayout_q->setObjectName("listeLayout_q");
        listeLayout_q->setContentsMargins(10, 10, 10, 10);
        tableWidget_quais = new QTableWidget(groupBox_liste_q);
        if (tableWidget_quais->columnCount() < 5)
            tableWidget_quais->setColumnCount(5);
        QTableWidgetItem *__qtablewidgetitem25 = new QTableWidgetItem();
        tableWidget_quais->setHorizontalHeaderItem(0, __qtablewidgetitem25);
        QTableWidgetItem *__qtablewidgetitem26 = new QTableWidgetItem();
        tableWidget_quais->setHorizontalHeaderItem(1, __qtablewidgetitem26);
        QTableWidgetItem *__qtablewidgetitem27 = new QTableWidgetItem();
        tableWidget_quais->setHorizontalHeaderItem(2, __qtablewidgetitem27);
        QTableWidgetItem *__qtablewidgetitem28 = new QTableWidgetItem();
        tableWidget_quais->setHorizontalHeaderItem(3, __qtablewidgetitem28);
        QTableWidgetItem *__qtablewidgetitem29 = new QTableWidgetItem();
        tableWidget_quais->setHorizontalHeaderItem(4, __qtablewidgetitem29);
        tableWidget_quais->setObjectName("tableWidget_quais");
        tableWidget_quais->setAlternatingRowColors(true);
        tableWidget_quais->setSelectionMode(QAbstractItemView::SelectionMode::SingleSelection);
        tableWidget_quais->setSelectionBehavior(QAbstractItemView::SelectionBehavior::SelectRows);
        tableWidget_quais->setShowGrid(true);
        tableWidget_quais->horizontalHeader()->setStretchLastSection(true);

        listeLayout_q->addWidget(tableWidget_quais);


        centerPanelLayout_q->addWidget(groupBox_liste_q);

        statsFrame_q = new QFrame(centerPanel_q);
        statsFrame_q->setObjectName("statsFrame_q");
        statsFrame_q->setMinimumSize(QSize(0, 72));
        statsFrame_q->setMaximumSize(QSize(16777215, 80));
        statsFrame_q->setFrameShape(QFrame::Shape::NoFrame);
        statsLayout_q = new QHBoxLayout(statsFrame_q);
        statsLayout_q->setSpacing(8);
        statsLayout_q->setObjectName("statsLayout_q");
        statsLayout_q->setContentsMargins(0, 0, 0, 0);
        statCard1_q = new QFrame(statsFrame_q);
        statCard1_q->setObjectName("statCard1_q");
        statCard1_q->setMinimumSize(QSize(100, 64));
        statCard1_q->setFrameShape(QFrame::Shape::Box);
        statCard1_q->setFrameShadow(QFrame::Shadow::Raised);
        statCard1Layout_q = new QVBoxLayout(statCard1_q);
        statCard1Layout_q->setSpacing(2);
        statCard1Layout_q->setObjectName("statCard1Layout_q");
        statCard1Layout_q->setContentsMargins(10, 8, 10, 8);
        label_stat1_value = new QLabel(statCard1_q);
        label_stat1_value->setObjectName("label_stat1_value");
        label_stat1_value->setAlignment(Qt::AlignmentFlag::AlignCenter);

        statCard1Layout_q->addWidget(label_stat1_value);

        label_stat1_label = new QLabel(statCard1_q);
        label_stat1_label->setObjectName("label_stat1_label");
        label_stat1_label->setAlignment(Qt::AlignmentFlag::AlignCenter);

        statCard1Layout_q->addWidget(label_stat1_label);


        statsLayout_q->addWidget(statCard1_q);

        statCard2_q = new QFrame(statsFrame_q);
        statCard2_q->setObjectName("statCard2_q");
        statCard2_q->setMinimumSize(QSize(100, 64));
        statCard2_q->setFrameShape(QFrame::Shape::Box);
        statCard2_q->setFrameShadow(QFrame::Shadow::Raised);
        statCard2Layout_q = new QVBoxLayout(statCard2_q);
        statCard2Layout_q->setSpacing(2);
        statCard2Layout_q->setObjectName("statCard2Layout_q");
        statCard2Layout_q->setContentsMargins(10, 8, 10, 8);
        label_stat2_value = new QLabel(statCard2_q);
        label_stat2_value->setObjectName("label_stat2_value");
        label_stat2_value->setAlignment(Qt::AlignmentFlag::AlignCenter);

        statCard2Layout_q->addWidget(label_stat2_value);

        label_stat2_label = new QLabel(statCard2_q);
        label_stat2_label->setObjectName("label_stat2_label");
        label_stat2_label->setAlignment(Qt::AlignmentFlag::AlignCenter);

        statCard2Layout_q->addWidget(label_stat2_label);


        statsLayout_q->addWidget(statCard2_q);

        statCard3_q = new QFrame(statsFrame_q);
        statCard3_q->setObjectName("statCard3_q");
        statCard3_q->setMinimumSize(QSize(100, 64));
        statCard3_q->setFrameShape(QFrame::Shape::Box);
        statCard3_q->setFrameShadow(QFrame::Shadow::Raised);
        statCard3Layout_q = new QVBoxLayout(statCard3_q);
        statCard3Layout_q->setSpacing(2);
        statCard3Layout_q->setObjectName("statCard3Layout_q");
        statCard3Layout_q->setContentsMargins(10, 8, 10, 8);
        label_stat3_value = new QLabel(statCard3_q);
        label_stat3_value->setObjectName("label_stat3_value");
        label_stat3_value->setAlignment(Qt::AlignmentFlag::AlignCenter);

        statCard3Layout_q->addWidget(label_stat3_value);

        label_stat3_label = new QLabel(statCard3_q);
        label_stat3_label->setObjectName("label_stat3_label");
        label_stat3_label->setAlignment(Qt::AlignmentFlag::AlignCenter);

        statCard3Layout_q->addWidget(label_stat3_label);


        statsLayout_q->addWidget(statCard3_q);

        statCard4_q = new QFrame(statsFrame_q);
        statCard4_q->setObjectName("statCard4_q");
        statCard4_q->setMinimumSize(QSize(100, 64));
        statCard4_q->setFrameShape(QFrame::Shape::Box);
        statCard4_q->setFrameShadow(QFrame::Shadow::Raised);
        statCard4Layout_q = new QVBoxLayout(statCard4_q);
        statCard4Layout_q->setSpacing(2);
        statCard4Layout_q->setObjectName("statCard4Layout_q");
        statCard4Layout_q->setContentsMargins(10, 8, 10, 8);
        label_stat4_value = new QLabel(statCard4_q);
        label_stat4_value->setObjectName("label_stat4_value");
        label_stat4_value->setAlignment(Qt::AlignmentFlag::AlignCenter);

        statCard4Layout_q->addWidget(label_stat4_value);

        label_stat4_label = new QLabel(statCard4_q);
        label_stat4_label->setObjectName("label_stat4_label");
        label_stat4_label->setAlignment(Qt::AlignmentFlag::AlignCenter);

        statCard4Layout_q->addWidget(label_stat4_label);


        statsLayout_q->addWidget(statCard4_q);

        horizontalSpacer_stats_q = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        statsLayout_q->addItem(horizontalSpacer_stats_q);

        pushButton_export = new QPushButton(statsFrame_q);
        pushButton_export->setObjectName("pushButton_export");
        pushButton_export->setMinimumSize(QSize(130, 40));

        statsLayout_q->addWidget(pushButton_export);

        pushButton_tri_capacite = new QPushButton(statsFrame_q);
        pushButton_tri_capacite->setObjectName("pushButton_tri_capacite");
        pushButton_tri_capacite->setMinimumSize(QSize(130, 40));

        statsLayout_q->addWidget(pushButton_tri_capacite);


        centerPanelLayout_q->addWidget(statsFrame_q);


        mainContentLayout_q->addWidget(centerPanel_q);

        mainContentLayout_q->setStretch(1, 1);

        verticalLayout_main_q->addLayout(mainContentLayout_q);

        stackedWidget->addWidget(page_quais);
        page_produits = new QWidget();
        page_produits->setObjectName("page_produits");
        verticalLayout_produits_page = new QVBoxLayout(page_produits);
        verticalLayout_produits_page->setSpacing(0);
        verticalLayout_produits_page->setObjectName("verticalLayout_produits_page");
        verticalLayout_produits_page->setContentsMargins(0, 0, 0, 0);
        verticalLayout_main_pr = new QVBoxLayout();
        verticalLayout_main_pr->setSpacing(0);
        verticalLayout_main_pr->setObjectName("verticalLayout_main_pr");
        verticalLayout_main_pr->setContentsMargins(0, 0, 0, 0);
        headerFrame_pr = new QFrame(page_produits);
        headerFrame_pr->setObjectName("headerFrame_pr");
        headerFrame_pr->setMinimumSize(QSize(0, 72));
        headerFrame_pr->setMaximumSize(QSize(16777215, 72));
        headerFrame_pr->setFrameShape(QFrame::Shape::NoFrame);
        headerLayout_pr = new QHBoxLayout(headerFrame_pr);
        headerLayout_pr->setSpacing(14);
        headerLayout_pr->setObjectName("headerLayout_pr");
        headerLayout_pr->setContentsMargins(20, 0, 16, 0);
        label_logo_pr = new QLabel(headerFrame_pr);
        label_logo_pr->setObjectName("label_logo_pr");
        label_logo_pr->setMinimumSize(QSize(48, 48));
        label_logo_pr->setMaximumSize(QSize(48, 48));
        label_logo_pr->setAlignment(Qt::AlignmentFlag::AlignCenter);

        headerLayout_pr->addWidget(label_logo_pr);

        titleLayout_pr = new QVBoxLayout();
        titleLayout_pr->setSpacing(2);
        titleLayout_pr->setObjectName("titleLayout_pr");
        label_title_pr = new QLabel(headerFrame_pr);
        label_title_pr->setObjectName("label_title_pr");

        titleLayout_pr->addWidget(label_title_pr);

        label_subtitle_pr = new QLabel(headerFrame_pr);
        label_subtitle_pr->setObjectName("label_subtitle_pr");

        titleLayout_pr->addWidget(label_subtitle_pr);


        headerLayout_pr->addLayout(titleLayout_pr);

        headerSpacer_pr = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        headerLayout_pr->addItem(headerSpacer_pr);

        pushButton_fullscreen_pr = new QPushButton(headerFrame_pr);
        pushButton_fullscreen_pr->setObjectName("pushButton_fullscreen_pr");
        pushButton_fullscreen_pr->setMinimumSize(QSize(38, 38));
        pushButton_fullscreen_pr->setMaximumSize(QSize(38, 38));

        headerLayout_pr->addWidget(pushButton_fullscreen_pr);

        userInfoLayout_pr = new QVBoxLayout();
        userInfoLayout_pr->setSpacing(3);
        userInfoLayout_pr->setObjectName("userInfoLayout_pr");
        label_user_info_pr = new QLabel(headerFrame_pr);
        label_user_info_pr->setObjectName("label_user_info_pr");
        label_user_info_pr->setAlignment(Qt::AlignmentFlag::AlignRight|Qt::AlignmentFlag::AlignTrailing|Qt::AlignmentFlag::AlignVCenter);

        userInfoLayout_pr->addWidget(label_user_info_pr);

        label_date_info_pr = new QLabel(headerFrame_pr);
        label_date_info_pr->setObjectName("label_date_info_pr");
        label_date_info_pr->setAlignment(Qt::AlignmentFlag::AlignRight|Qt::AlignmentFlag::AlignTrailing|Qt::AlignmentFlag::AlignVCenter);

        userInfoLayout_pr->addWidget(label_date_info_pr);


        headerLayout_pr->addLayout(userInfoLayout_pr);


        verticalLayout_main_pr->addWidget(headerFrame_pr);

        navFrame_pr = new QFrame(page_produits);
        navFrame_pr->setObjectName("navFrame_pr");
        navFrame_pr->setMinimumSize(QSize(0, 56));
        navFrame_pr->setMaximumSize(QSize(16777215, 56));
        navFrame_pr->setFrameShape(QFrame::Shape::NoFrame);
        navLayout_pr = new QHBoxLayout(navFrame_pr);
        navLayout_pr->setSpacing(6);
        navLayout_pr->setObjectName("navLayout_pr");
        navLayout_pr->setContentsMargins(16, 8, 16, 8);
        pushButton_nav_bateaux_pr = new QPushButton(navFrame_pr);
        pushButton_nav_bateaux_pr->setObjectName("pushButton_nav_bateaux_pr");
        pushButton_nav_bateaux_pr->setMinimumSize(QSize(0, 38));
        pushButton_nav_bateaux_pr->setCheckable(true);

        navLayout_pr->addWidget(pushButton_nav_bateaux_pr);

        pushButton_nav_pecheurs_pr = new QPushButton(navFrame_pr);
        pushButton_nav_pecheurs_pr->setObjectName("pushButton_nav_pecheurs_pr");
        pushButton_nav_pecheurs_pr->setMinimumSize(QSize(0, 38));
        pushButton_nav_pecheurs_pr->setCheckable(true);

        navLayout_pr->addWidget(pushButton_nav_pecheurs_pr);

        pushButton_nav_factures_pr = new QPushButton(navFrame_pr);
        pushButton_nav_factures_pr->setObjectName("pushButton_nav_factures_pr");
        pushButton_nav_factures_pr->setMinimumSize(QSize(0, 38));
        pushButton_nav_factures_pr->setCheckable(true);

        navLayout_pr->addWidget(pushButton_nav_factures_pr);

        pushButton_nav_captures_pr = new QPushButton(navFrame_pr);
        pushButton_nav_captures_pr->setObjectName("pushButton_nav_captures_pr");
        pushButton_nav_captures_pr->setMinimumSize(QSize(0, 38));
        pushButton_nav_captures_pr->setCheckable(true);
        pushButton_nav_captures_pr->setChecked(true);

        navLayout_pr->addWidget(pushButton_nav_captures_pr);

        pushButton_nav_employes_pr = new QPushButton(navFrame_pr);
        pushButton_nav_employes_pr->setObjectName("pushButton_nav_employes_pr");
        pushButton_nav_employes_pr->setMinimumSize(QSize(0, 38));
        pushButton_nav_employes_pr->setCheckable(true);

        navLayout_pr->addWidget(pushButton_nav_employes_pr);

        pushButton_nav_parkings_pr = new QPushButton(navFrame_pr);
        pushButton_nav_parkings_pr->setObjectName("pushButton_nav_parkings_pr");
        pushButton_nav_parkings_pr->setMinimumSize(QSize(0, 38));
        pushButton_nav_parkings_pr->setCheckable(true);

        navLayout_pr->addWidget(pushButton_nav_parkings_pr);

        navSpacer_pr = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        navLayout_pr->addItem(navSpacer_pr);


        verticalLayout_main_pr->addWidget(navFrame_pr);

        mainContentLayout_pr = new QHBoxLayout();
        mainContentLayout_pr->setSpacing(12);
        mainContentLayout_pr->setObjectName("mainContentLayout_pr");
        mainContentLayout_pr->setContentsMargins(14, 14, 14, 10);
        leftPanel_pr = new QFrame(page_produits);
        leftPanel_pr->setObjectName("leftPanel_pr");
        leftPanel_pr->setMinimumSize(QSize(260, 0));
        leftPanel_pr->setMaximumSize(QSize(300, 16777215));
        leftPanel_pr->setFrameShape(QFrame::Shape::NoFrame);
        leftPanelLayout_pr = new QVBoxLayout(leftPanel_pr);
        leftPanelLayout_pr->setSpacing(0);
        leftPanelLayout_pr->setObjectName("leftPanelLayout_pr");
        leftPanelLayout_pr->setContentsMargins(0, 0, 0, 0);
        groupBox_produit_pr = new QGroupBox(leftPanel_pr);
        groupBox_produit_pr->setObjectName("groupBox_produit_pr");
        ajoutLayout_pr = new QVBoxLayout(groupBox_produit_pr);
        ajoutLayout_pr->setSpacing(6);
        ajoutLayout_pr->setObjectName("ajoutLayout_pr");
        ajoutLayout_pr->setContentsMargins(14, 14, 14, 14);
        label_nom_produit_pr = new QLabel(groupBox_produit_pr);
        label_nom_produit_pr->setObjectName("label_nom_produit_pr");

        ajoutLayout_pr->addWidget(label_nom_produit_pr);

        lineEdit_nom_produit_pr = new QLineEdit(groupBox_produit_pr);
        lineEdit_nom_produit_pr->setObjectName("lineEdit_nom_produit_pr");

        ajoutLayout_pr->addWidget(lineEdit_nom_produit_pr);

        label_categorie_pr = new QLabel(groupBox_produit_pr);
        label_categorie_pr->setObjectName("label_categorie_pr");

        ajoutLayout_pr->addWidget(label_categorie_pr);

        comboBox_categorie_pr = new QComboBox(groupBox_produit_pr);
        comboBox_categorie_pr->addItem(QString());
        comboBox_categorie_pr->addItem(QString());
        comboBox_categorie_pr->addItem(QString());
        comboBox_categorie_pr->addItem(QString());
        comboBox_categorie_pr->setObjectName("comboBox_categorie_pr");

        ajoutLayout_pr->addWidget(comboBox_categorie_pr);

        label_prix_unitaire_pr = new QLabel(groupBox_produit_pr);
        label_prix_unitaire_pr->setObjectName("label_prix_unitaire_pr");

        ajoutLayout_pr->addWidget(label_prix_unitaire_pr);

        doubleSpinBox_prix_unitaire_pr = new QDoubleSpinBox(groupBox_produit_pr);
        doubleSpinBox_prix_unitaire_pr->setObjectName("doubleSpinBox_prix_unitaire_pr");
        doubleSpinBox_prix_unitaire_pr->setMaximum(9999.989999999999782);
        doubleSpinBox_prix_unitaire_pr->setSingleStep(0.500000000000000);

        ajoutLayout_pr->addWidget(doubleSpinBox_prix_unitaire_pr);

        label_stock_pr = new QLabel(groupBox_produit_pr);
        label_stock_pr->setObjectName("label_stock_pr");

        ajoutLayout_pr->addWidget(label_stock_pr);

        doubleSpinBox_stock_pr = new QDoubleSpinBox(groupBox_produit_pr);
        doubleSpinBox_stock_pr->setObjectName("doubleSpinBox_stock_pr");
        doubleSpinBox_stock_pr->setMaximum(99999.990000000005239);
        doubleSpinBox_stock_pr->setSingleStep(1.000000000000000);

        ajoutLayout_pr->addWidget(doubleSpinBox_stock_pr);

        label_origine_pr = new QLabel(groupBox_produit_pr);
        label_origine_pr->setObjectName("label_origine_pr");

        ajoutLayout_pr->addWidget(label_origine_pr);

        lineEdit_origine_pr = new QLineEdit(groupBox_produit_pr);
        lineEdit_origine_pr->setObjectName("lineEdit_origine_pr");

        ajoutLayout_pr->addWidget(lineEdit_origine_pr);

        label_statut_pr = new QLabel(groupBox_produit_pr);
        label_statut_pr->setObjectName("label_statut_pr");

        ajoutLayout_pr->addWidget(label_statut_pr);

        comboBox_statut_pr = new QComboBox(groupBox_produit_pr);
        comboBox_statut_pr->addItem(QString());
        comboBox_statut_pr->addItem(QString());
        comboBox_statut_pr->addItem(QString());
        comboBox_statut_pr->setObjectName("comboBox_statut_pr");

        ajoutLayout_pr->addWidget(comboBox_statut_pr);

        verticalSpacer_ajout_pr = new QSpacerItem(20, 12, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);

        ajoutLayout_pr->addItem(verticalSpacer_ajout_pr);

        pushButton_ajouter_pr = new QPushButton(groupBox_produit_pr);
        pushButton_ajouter_pr->setObjectName("pushButton_ajouter_pr");
        pushButton_ajouter_pr->setMinimumSize(QSize(0, 40));

        ajoutLayout_pr->addWidget(pushButton_ajouter_pr);

        pushButton_modifier_pr = new QPushButton(groupBox_produit_pr);
        pushButton_modifier_pr->setObjectName("pushButton_modifier_pr");
        pushButton_modifier_pr->setEnabled(false);
        pushButton_modifier_pr->setMinimumSize(QSize(0, 40));
        pushButton_modifier_pr->setVisible(false);

        ajoutLayout_pr->addWidget(pushButton_modifier_pr);

        pushButton_supprimer_pr = new QPushButton(groupBox_produit_pr);
        pushButton_supprimer_pr->setObjectName("pushButton_supprimer_pr");
        pushButton_supprimer_pr->setEnabled(false);
        pushButton_supprimer_pr->setMinimumSize(QSize(0, 38));
        pushButton_supprimer_pr->setVisible(false);

        ajoutLayout_pr->addWidget(pushButton_supprimer_pr);

        pushButton_annuler_pr = new QPushButton(groupBox_produit_pr);
        pushButton_annuler_pr->setObjectName("pushButton_annuler_pr");
        pushButton_annuler_pr->setMinimumSize(QSize(0, 36));
        pushButton_annuler_pr->setVisible(false);

        ajoutLayout_pr->addWidget(pushButton_annuler_pr);


        leftPanelLayout_pr->addWidget(groupBox_produit_pr);


        mainContentLayout_pr->addWidget(leftPanel_pr);

        centerPanel_pr = new QFrame(page_produits);
        centerPanel_pr->setObjectName("centerPanel_pr");
        centerPanel_pr->setFrameShape(QFrame::Shape::NoFrame);
        centerPanelLayout_pr = new QVBoxLayout(centerPanel_pr);
        centerPanelLayout_pr->setSpacing(10);
        centerPanelLayout_pr->setObjectName("centerPanelLayout_pr");
        centerPanelLayout_pr->setContentsMargins(0, 0, 0, 0);
        searchFrame_pr = new QFrame(centerPanel_pr);
        searchFrame_pr->setObjectName("searchFrame_pr");
        searchFrame_pr->setMaximumSize(QSize(16777215, 46));
        searchFrame_pr->setFrameShape(QFrame::Shape::NoFrame);
        searchLayout_pr = new QHBoxLayout(searchFrame_pr);
        searchLayout_pr->setSpacing(8);
        searchLayout_pr->setObjectName("searchLayout_pr");
        searchLayout_pr->setContentsMargins(0, 0, 0, 0);
        lineEdit_recherche_pr = new QLineEdit(searchFrame_pr);
        lineEdit_recherche_pr->setObjectName("lineEdit_recherche_pr");
        lineEdit_recherche_pr->setMinimumSize(QSize(0, 38));

        searchLayout_pr->addWidget(lineEdit_recherche_pr);

        comboBox_tri_pr = new QComboBox(searchFrame_pr);
        comboBox_tri_pr->addItem(QString());
        comboBox_tri_pr->addItem(QString());
        comboBox_tri_pr->addItem(QString());
        comboBox_tri_pr->addItem(QString());
        comboBox_tri_pr->addItem(QString());
        comboBox_tri_pr->addItem(QString());
        comboBox_tri_pr->setObjectName("comboBox_tri_pr");
        comboBox_tri_pr->setMinimumSize(QSize(200, 38));

        searchLayout_pr->addWidget(comboBox_tri_pr);

        pushButton_reset_filtres_pr = new QPushButton(searchFrame_pr);
        pushButton_reset_filtres_pr->setObjectName("pushButton_reset_filtres_pr");
        pushButton_reset_filtres_pr->setMinimumSize(QSize(38, 38));
        pushButton_reset_filtres_pr->setMaximumSize(QSize(38, 38));

        searchLayout_pr->addWidget(pushButton_reset_filtres_pr);


        centerPanelLayout_pr->addWidget(searchFrame_pr);

        groupBox_liste_pr = new QGroupBox(centerPanel_pr);
        groupBox_liste_pr->setObjectName("groupBox_liste_pr");
        listeLayout_pr = new QVBoxLayout(groupBox_liste_pr);
        listeLayout_pr->setSpacing(0);
        listeLayout_pr->setObjectName("listeLayout_pr");
        listeLayout_pr->setContentsMargins(10, 10, 10, 10);
        tableWidget_produits_pr = new QTableWidget(groupBox_liste_pr);
        if (tableWidget_produits_pr->columnCount() < 7)
            tableWidget_produits_pr->setColumnCount(7);
        QTableWidgetItem *__qtablewidgetitem30 = new QTableWidgetItem();
        tableWidget_produits_pr->setHorizontalHeaderItem(0, __qtablewidgetitem30);
        QTableWidgetItem *__qtablewidgetitem31 = new QTableWidgetItem();
        tableWidget_produits_pr->setHorizontalHeaderItem(1, __qtablewidgetitem31);
        QTableWidgetItem *__qtablewidgetitem32 = new QTableWidgetItem();
        tableWidget_produits_pr->setHorizontalHeaderItem(2, __qtablewidgetitem32);
        QTableWidgetItem *__qtablewidgetitem33 = new QTableWidgetItem();
        tableWidget_produits_pr->setHorizontalHeaderItem(3, __qtablewidgetitem33);
        QTableWidgetItem *__qtablewidgetitem34 = new QTableWidgetItem();
        tableWidget_produits_pr->setHorizontalHeaderItem(4, __qtablewidgetitem34);
        QTableWidgetItem *__qtablewidgetitem35 = new QTableWidgetItem();
        tableWidget_produits_pr->setHorizontalHeaderItem(5, __qtablewidgetitem35);
        QTableWidgetItem *__qtablewidgetitem36 = new QTableWidgetItem();
        tableWidget_produits_pr->setHorizontalHeaderItem(6, __qtablewidgetitem36);
        tableWidget_produits_pr->setObjectName("tableWidget_produits_pr");
        tableWidget_produits_pr->setAlternatingRowColors(true);
        tableWidget_produits_pr->setSelectionMode(QAbstractItemView::SelectionMode::SingleSelection);
        tableWidget_produits_pr->setSelectionBehavior(QAbstractItemView::SelectionBehavior::SelectRows);
        tableWidget_produits_pr->setShowGrid(true);
        tableWidget_produits_pr->horizontalHeader()->setStretchLastSection(true);

        listeLayout_pr->addWidget(tableWidget_produits_pr);


        centerPanelLayout_pr->addWidget(groupBox_liste_pr);

        statsFrame_pr = new QFrame(centerPanel_pr);
        statsFrame_pr->setObjectName("statsFrame_pr");
        statsFrame_pr->setMinimumSize(QSize(0, 72));
        statsFrame_pr->setMaximumSize(QSize(16777215, 80));
        statsFrame_pr->setFrameShape(QFrame::Shape::NoFrame);
        statsLayout_pr = new QHBoxLayout(statsFrame_pr);
        statsLayout_pr->setSpacing(8);
        statsLayout_pr->setObjectName("statsLayout_pr");
        statsLayout_pr->setContentsMargins(0, 0, 0, 0);
        statCard1_pr = new QFrame(statsFrame_pr);
        statCard1_pr->setObjectName("statCard1_pr");
        statCard1_pr->setMinimumSize(QSize(100, 64));
        statCard1_pr->setFrameShape(QFrame::Shape::Box);
        statCard1_pr->setFrameShadow(QFrame::Shadow::Raised);
        statCard1Layout_pr = new QVBoxLayout(statCard1_pr);
        statCard1Layout_pr->setSpacing(2);
        statCard1Layout_pr->setObjectName("statCard1Layout_pr");
        statCard1Layout_pr->setContentsMargins(10, 8, 10, 8);
        label_total_count_pr = new QLabel(statCard1_pr);
        label_total_count_pr->setObjectName("label_total_count_pr");
        label_total_count_pr->setAlignment(Qt::AlignmentFlag::AlignCenter);

        statCard1Layout_pr->addWidget(label_total_count_pr);

        label_total_text_pr = new QLabel(statCard1_pr);
        label_total_text_pr->setObjectName("label_total_text_pr");
        label_total_text_pr->setAlignment(Qt::AlignmentFlag::AlignCenter);

        statCard1Layout_pr->addWidget(label_total_text_pr);


        statsLayout_pr->addWidget(statCard1_pr);

        statCard2_pr = new QFrame(statsFrame_pr);
        statCard2_pr->setObjectName("statCard2_pr");
        statCard2_pr->setMinimumSize(QSize(100, 64));
        statCard2_pr->setFrameShape(QFrame::Shape::Box);
        statCard2_pr->setFrameShadow(QFrame::Shadow::Raised);
        statCard2Layout_pr = new QVBoxLayout(statCard2_pr);
        statCard2Layout_pr->setSpacing(2);
        statCard2Layout_pr->setObjectName("statCard2Layout_pr");
        statCard2Layout_pr->setContentsMargins(10, 8, 10, 8);
        label_disponible_count_pr = new QLabel(statCard2_pr);
        label_disponible_count_pr->setObjectName("label_disponible_count_pr");
        label_disponible_count_pr->setAlignment(Qt::AlignmentFlag::AlignCenter);

        statCard2Layout_pr->addWidget(label_disponible_count_pr);

        label_disponible_text_pr = new QLabel(statCard2_pr);
        label_disponible_text_pr->setObjectName("label_disponible_text_pr");
        label_disponible_text_pr->setAlignment(Qt::AlignmentFlag::AlignCenter);

        statCard2Layout_pr->addWidget(label_disponible_text_pr);


        statsLayout_pr->addWidget(statCard2_pr);

        statCard3_pr = new QFrame(statsFrame_pr);
        statCard3_pr->setObjectName("statCard3_pr");
        statCard3_pr->setMinimumSize(QSize(100, 64));
        statCard3_pr->setFrameShape(QFrame::Shape::Box);
        statCard3_pr->setFrameShadow(QFrame::Shadow::Raised);
        statCard3Layout_pr = new QVBoxLayout(statCard3_pr);
        statCard3Layout_pr->setSpacing(2);
        statCard3Layout_pr->setObjectName("statCard3Layout_pr");
        statCard3Layout_pr->setContentsMargins(10, 8, 10, 8);
        label_attente_count_pr = new QLabel(statCard3_pr);
        label_attente_count_pr->setObjectName("label_attente_count_pr");
        label_attente_count_pr->setAlignment(Qt::AlignmentFlag::AlignCenter);

        statCard3Layout_pr->addWidget(label_attente_count_pr);

        label_attente_text_pr = new QLabel(statCard3_pr);
        label_attente_text_pr->setObjectName("label_attente_text_pr");
        label_attente_text_pr->setAlignment(Qt::AlignmentFlag::AlignCenter);

        statCard3Layout_pr->addWidget(label_attente_text_pr);


        statsLayout_pr->addWidget(statCard3_pr);

        statCard4_pr = new QFrame(statsFrame_pr);
        statCard4_pr->setObjectName("statCard4_pr");
        statCard4_pr->setMinimumSize(QSize(100, 64));
        statCard4_pr->setFrameShape(QFrame::Shape::Box);
        statCard4_pr->setFrameShadow(QFrame::Shadow::Raised);
        statCard4Layout_pr = new QVBoxLayout(statCard4_pr);
        statCard4Layout_pr->setSpacing(2);
        statCard4Layout_pr->setObjectName("statCard4Layout_pr");
        statCard4Layout_pr->setContentsMargins(10, 8, 10, 8);
        label_epuise_count_pr = new QLabel(statCard4_pr);
        label_epuise_count_pr->setObjectName("label_epuise_count_pr");
        label_epuise_count_pr->setAlignment(Qt::AlignmentFlag::AlignCenter);

        statCard4Layout_pr->addWidget(label_epuise_count_pr);

        label_epuise_text_pr = new QLabel(statCard4_pr);
        label_epuise_text_pr->setObjectName("label_epuise_text_pr");
        label_epuise_text_pr->setAlignment(Qt::AlignmentFlag::AlignCenter);

        statCard4Layout_pr->addWidget(label_epuise_text_pr);


        statsLayout_pr->addWidget(statCard4_pr);

        horizontalSpacer_stats_pr = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        statsLayout_pr->addItem(horizontalSpacer_stats_pr);

        pushButton_exporter_pr = new QPushButton(statsFrame_pr);
        pushButton_exporter_pr->setObjectName("pushButton_exporter_pr");
        pushButton_exporter_pr->setMinimumSize(QSize(130, 40));

        statsLayout_pr->addWidget(pushButton_exporter_pr);

        pushButton_statistiques_pr = new QPushButton(statsFrame_pr);
        pushButton_statistiques_pr->setObjectName("pushButton_statistiques_pr");
        pushButton_statistiques_pr->setMinimumSize(QSize(130, 40));

        statsLayout_pr->addWidget(pushButton_statistiques_pr);

        pushButton_classement_pr = new QPushButton(statsFrame_pr);
        pushButton_classement_pr->setObjectName("pushButton_classement_pr");
        pushButton_classement_pr->setMinimumSize(QSize(130, 40));

        statsLayout_pr->addWidget(pushButton_classement_pr);

        pushButton_archivage_pr = new QPushButton(statsFrame_pr);
        pushButton_archivage_pr->setObjectName("pushButton_archivage_pr");
        pushButton_archivage_pr->setMinimumSize(QSize(130, 40));

        statsLayout_pr->addWidget(pushButton_archivage_pr);

        pushButton_voir_archive_pr = new QPushButton(statsFrame_pr);
        pushButton_voir_archive_pr->setObjectName("pushButton_voir_archive_pr");
        pushButton_voir_archive_pr->setMinimumSize(QSize(130, 40));

        statsLayout_pr->addWidget(pushButton_voir_archive_pr);

        pushButton_prediction_ia_pr = new QPushButton(statsFrame_pr);
        pushButton_prediction_ia_pr->setObjectName("pushButton_prediction_ia_pr");
        pushButton_prediction_ia_pr->setMinimumSize(QSize(130, 40));

        statsLayout_pr->addWidget(pushButton_prediction_ia_pr);


        centerPanelLayout_pr->addWidget(statsFrame_pr);


        mainContentLayout_pr->addWidget(centerPanel_pr);

        mainContentLayout_pr->setStretch(1, 1);

        verticalLayout_main_pr->addLayout(mainContentLayout_pr);


        verticalLayout_produits_page->addLayout(verticalLayout_main_pr);

        stackedWidget->addWidget(page_produits);
        page_finances = new QWidget();
        page_finances->setObjectName("page_finances");
        verticalLayout_main_f = new QVBoxLayout(page_finances);
        verticalLayout_main_f->setSpacing(0);
        verticalLayout_main_f->setObjectName("verticalLayout_main_f");
        verticalLayout_main_f->setContentsMargins(0, 0, 0, 0);
        headerFrame_f = new QFrame(page_finances);
        headerFrame_f->setObjectName("headerFrame_f");
        headerFrame_f->setMinimumSize(QSize(0, 72));
        headerFrame_f->setMaximumSize(QSize(16777215, 72));
        headerFrame_f->setFrameShape(QFrame::Shape::NoFrame);
        headerLayout_f = new QHBoxLayout(headerFrame_f);
        headerLayout_f->setSpacing(14);
        headerLayout_f->setObjectName("headerLayout_f");
        headerLayout_f->setContentsMargins(20, 12, 16, 12);
        label_logo_f = new QLabel(headerFrame_f);
        label_logo_f->setObjectName("label_logo_f");
        label_logo_f->setMinimumSize(QSize(48, 48));
        label_logo_f->setMaximumSize(QSize(48, 48));
        label_logo_f->setAlignment(Qt::AlignmentFlag::AlignCenter);

        headerLayout_f->addWidget(label_logo_f);

        titleLayout_f = new QVBoxLayout();
        titleLayout_f->setSpacing(2);
        titleLayout_f->setObjectName("titleLayout_f");
        label_title_f = new QLabel(headerFrame_f);
        label_title_f->setObjectName("label_title_f");

        titleLayout_f->addWidget(label_title_f);

        label_subtitle_f = new QLabel(headerFrame_f);
        label_subtitle_f->setObjectName("label_subtitle_f");

        titleLayout_f->addWidget(label_subtitle_f);


        headerLayout_f->addLayout(titleLayout_f);

        headerSpacer_f = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        headerLayout_f->addItem(headerSpacer_f);

        pushButton_fullscreen_f = new QPushButton(headerFrame_f);
        pushButton_fullscreen_f->setObjectName("pushButton_fullscreen_f");
        pushButton_fullscreen_f->setMinimumSize(QSize(38, 38));
        pushButton_fullscreen_f->setMaximumSize(QSize(38, 38));

        headerLayout_f->addWidget(pushButton_fullscreen_f);

        userInfoLayout_f = new QVBoxLayout();
        userInfoLayout_f->setSpacing(3);
        userInfoLayout_f->setObjectName("userInfoLayout_f");
        label_user_info_f = new QLabel(headerFrame_f);
        label_user_info_f->setObjectName("label_user_info_f");
        label_user_info_f->setAlignment(Qt::AlignmentFlag::AlignRight|Qt::AlignmentFlag::AlignTrailing|Qt::AlignmentFlag::AlignVCenter);

        userInfoLayout_f->addWidget(label_user_info_f);

        label_date_info_f = new QLabel(headerFrame_f);
        label_date_info_f->setObjectName("label_date_info_f");
        label_date_info_f->setAlignment(Qt::AlignmentFlag::AlignRight|Qt::AlignmentFlag::AlignTrailing|Qt::AlignmentFlag::AlignVCenter);

        userInfoLayout_f->addWidget(label_date_info_f);


        headerLayout_f->addLayout(userInfoLayout_f);


        verticalLayout_main_f->addWidget(headerFrame_f);

        navFrame_f = new QFrame(page_finances);
        navFrame_f->setObjectName("navFrame_f");
        navFrame_f->setMinimumSize(QSize(0, 56));
        navFrame_f->setMaximumSize(QSize(16777215, 56));
        navFrame_f->setFrameShape(QFrame::Shape::NoFrame);
        navLayout_f = new QHBoxLayout(navFrame_f);
        navLayout_f->setSpacing(6);
        navLayout_f->setObjectName("navLayout_f");
        navLayout_f->setContentsMargins(16, 8, 16, 8);
        pushButton_nav_bateaux_f = new QPushButton(navFrame_f);
        pushButton_nav_bateaux_f->setObjectName("pushButton_nav_bateaux_f");
        pushButton_nav_bateaux_f->setCheckable(true);

        navLayout_f->addWidget(pushButton_nav_bateaux_f);

        pushButton_nav_pecheurs_f = new QPushButton(navFrame_f);
        pushButton_nav_pecheurs_f->setObjectName("pushButton_nav_pecheurs_f");
        pushButton_nav_pecheurs_f->setCheckable(true);

        navLayout_f->addWidget(pushButton_nav_pecheurs_f);

        pushButton_nav_factures_f = new QPushButton(navFrame_f);
        pushButton_nav_factures_f->setObjectName("pushButton_nav_factures_f");
        pushButton_nav_factures_f->setCheckable(true);
        pushButton_nav_factures_f->setChecked(true);

        navLayout_f->addWidget(pushButton_nav_factures_f);

        pushButton_nav_captures_f = new QPushButton(navFrame_f);
        pushButton_nav_captures_f->setObjectName("pushButton_nav_captures_f");
        pushButton_nav_captures_f->setCheckable(true);

        navLayout_f->addWidget(pushButton_nav_captures_f);

        pushButton_nav_employes_f = new QPushButton(navFrame_f);
        pushButton_nav_employes_f->setObjectName("pushButton_nav_employes_f");
        pushButton_nav_employes_f->setCheckable(true);

        navLayout_f->addWidget(pushButton_nav_employes_f);

        pushButton_nav_parkings_f = new QPushButton(navFrame_f);
        pushButton_nav_parkings_f->setObjectName("pushButton_nav_parkings_f");
        pushButton_nav_parkings_f->setCheckable(true);

        navLayout_f->addWidget(pushButton_nav_parkings_f);

        navSpacer_f = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        navLayout_f->addItem(navSpacer_f);


        verticalLayout_main_f->addWidget(navFrame_f);

        mainContentLayout_f = new QHBoxLayout();
        mainContentLayout_f->setSpacing(12);
        mainContentLayout_f->setObjectName("mainContentLayout_f");
        mainContentLayout_f->setContentsMargins(12, 12, 12, 8);
        leftPanel_f = new QFrame(page_finances);
        leftPanel_f->setObjectName("leftPanel_f");
        leftPanel_f->setMinimumSize(QSize(260, 0));
        leftPanel_f->setMaximumSize(QSize(300, 16777215));
        leftPanel_f->setFrameShape(QFrame::Shape::NoFrame);
        leftPanelLayout_f = new QVBoxLayout(leftPanel_f);
        leftPanelLayout_f->setSpacing(0);
        leftPanelLayout_f->setObjectName("leftPanelLayout_f");
        leftPanelLayout_f->setContentsMargins(0, 0, 0, 0);
        groupBox_ajout_f = new QGroupBox(leftPanel_f);
        groupBox_ajout_f->setObjectName("groupBox_ajout_f");
        ajoutFormLayout_f = new QVBoxLayout(groupBox_ajout_f);
        ajoutFormLayout_f->setSpacing(6);
        ajoutFormLayout_f->setObjectName("ajoutFormLayout_f");
        ajoutFormLayout_f->setContentsMargins(14, 14, 14, 14);
        label_f = new QLabel(groupBox_ajout_f);
        label_f->setObjectName("label_f");

        ajoutFormLayout_f->addWidget(label_f);

        lineEdit_titre_add_f = new QLineEdit(groupBox_ajout_f);
        lineEdit_titre_add_f->setObjectName("lineEdit_titre_add_f");

        ajoutFormLayout_f->addWidget(lineEdit_titre_add_f);

        label_date_add_f = new QLabel(groupBox_ajout_f);
        label_date_add_f->setObjectName("label_date_add_f");

        ajoutFormLayout_f->addWidget(label_date_add_f);

        lineEdit_montant_add_f = new QLineEdit(groupBox_ajout_f);
        lineEdit_montant_add_f->setObjectName("lineEdit_montant_add_f");

        ajoutFormLayout_f->addWidget(lineEdit_montant_add_f);

        label_montant_add_f = new QLabel(groupBox_ajout_f);
        label_montant_add_f->setObjectName("label_montant_add_f");

        ajoutFormLayout_f->addWidget(label_montant_add_f);

        dateEdit_add_f = new QDateEdit(groupBox_ajout_f);
        dateEdit_add_f->setObjectName("dateEdit_add_f");
        dateEdit_add_f->setCalendarPopup(true);

        ajoutFormLayout_f->addWidget(dateEdit_add_f);

        label_type_add_f = new QLabel(groupBox_ajout_f);
        label_type_add_f->setObjectName("label_type_add_f");

        ajoutFormLayout_f->addWidget(label_type_add_f);

        comboBox_type_add_f = new QComboBox(groupBox_ajout_f);
        comboBox_type_add_f->addItem(QString());
        comboBox_type_add_f->addItem(QString());
        comboBox_type_add_f->setObjectName("comboBox_type_add_f");

        ajoutFormLayout_f->addWidget(comboBox_type_add_f);

        label_2_f = new QLabel(groupBox_ajout_f);
        label_2_f->setObjectName("label_2_f");

        ajoutFormLayout_f->addWidget(label_2_f);

        comboBox_sous_type_add_f = new QComboBox(groupBox_ajout_f);
        comboBox_sous_type_add_f->addItem(QString());
        comboBox_sous_type_add_f->addItem(QString());
        comboBox_sous_type_add_f->addItem(QString());
        comboBox_sous_type_add_f->addItem(QString());
        comboBox_sous_type_add_f->setObjectName("comboBox_sous_type_add_f");

        ajoutFormLayout_f->addWidget(comboBox_sous_type_add_f);

        label_3_f = new QLabel(groupBox_ajout_f);
        label_3_f->setObjectName("label_3_f");

        ajoutFormLayout_f->addWidget(label_3_f);

        comboBox_id_entite_f = new QComboBox(groupBox_ajout_f);
        comboBox_id_entite_f->setObjectName("comboBox_id_entite_f");

        ajoutFormLayout_f->addWidget(comboBox_id_entite_f);

        label_statut_add_f = new QLabel(groupBox_ajout_f);
        label_statut_add_f->setObjectName("label_statut_add_f");

        ajoutFormLayout_f->addWidget(label_statut_add_f);

        comboBox_statut_add_f = new QComboBox(groupBox_ajout_f);
        comboBox_statut_add_f->addItem(QString());
        comboBox_statut_add_f->addItem(QString());
        comboBox_statut_add_f->addItem(QString());
        comboBox_statut_add_f->setObjectName("comboBox_statut_add_f");

        ajoutFormLayout_f->addWidget(comboBox_statut_add_f);

        label_description_add_f = new QLabel(groupBox_ajout_f);
        label_description_add_f->setObjectName("label_description_add_f");

        ajoutFormLayout_f->addWidget(label_description_add_f);

        lineEdit_description_add_f = new QLineEdit(groupBox_ajout_f);
        lineEdit_description_add_f->setObjectName("lineEdit_description_add_f");

        ajoutFormLayout_f->addWidget(lineEdit_description_add_f);

        verticalSpacer_add_f = new QSpacerItem(20, 40, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);

        ajoutFormLayout_f->addItem(verticalSpacer_add_f);

        pushButton_ajouter_f = new QPushButton(groupBox_ajout_f);
        pushButton_ajouter_f->setObjectName("pushButton_ajouter_f");
        pushButton_ajouter_f->setMinimumSize(QSize(0, 40));

        ajoutFormLayout_f->addWidget(pushButton_ajouter_f);

        pushButton_renouveler_f = new QPushButton(groupBox_ajout_f);
        pushButton_renouveler_f->setObjectName("pushButton_renouveler_f");
        pushButton_renouveler_f->setMinimumSize(QSize(0, 38));
        pushButton_renouveler_f->setVisible(false);

        ajoutFormLayout_f->addWidget(pushButton_renouveler_f);

        pushButton_supprimer_f = new QPushButton(groupBox_ajout_f);
        pushButton_supprimer_f->setObjectName("pushButton_supprimer_f");
        pushButton_supprimer_f->setMinimumSize(QSize(0, 38));
        pushButton_supprimer_f->setVisible(false);

        ajoutFormLayout_f->addWidget(pushButton_supprimer_f);

        pushButton_modifier_f = new QPushButton(groupBox_ajout_f);
        pushButton_modifier_f->setObjectName("pushButton_modifier_f");
        pushButton_modifier_f->setMinimumSize(QSize(0, 36));
        pushButton_modifier_f->setVisible(false);

        ajoutFormLayout_f->addWidget(pushButton_modifier_f);


        leftPanelLayout_f->addWidget(groupBox_ajout_f);


        mainContentLayout_f->addWidget(leftPanel_f);

        centerPanel_f = new QFrame(page_finances);
        centerPanel_f->setObjectName("centerPanel_f");
        centerPanel_f->setFrameShape(QFrame::Shape::NoFrame);
        centerPanelLayout_f = new QVBoxLayout(centerPanel_f);
        centerPanelLayout_f->setSpacing(10);
        centerPanelLayout_f->setObjectName("centerPanelLayout_f");
        centerPanelLayout_f->setContentsMargins(0, 0, 0, 0);
        searchFrame_f = new QFrame(centerPanel_f);
        searchFrame_f->setObjectName("searchFrame_f");
        searchFrame_f->setMaximumSize(QSize(16777215, 46));
        searchFrame_f->setFrameShape(QFrame::Shape::NoFrame);
        searchLayout_f = new QHBoxLayout(searchFrame_f);
        searchLayout_f->setSpacing(8);
        searchLayout_f->setObjectName("searchLayout_f");
        searchLayout_f->setContentsMargins(0, 0, 0, 0);
        lineEdit_recherche_f = new QLineEdit(searchFrame_f);
        lineEdit_recherche_f->setObjectName("lineEdit_recherche_f");

        searchLayout_f->addWidget(lineEdit_recherche_f);

        comboBox_tri_f = new QComboBox(searchFrame_f);
        comboBox_tri_f->addItem(QString());
        comboBox_tri_f->addItem(QString());
        comboBox_tri_f->addItem(QString());
        comboBox_tri_f->addItem(QString());
        comboBox_tri_f->setObjectName("comboBox_tri_f");
        comboBox_tri_f->setMinimumSize(QSize(200, 0));

        searchLayout_f->addWidget(comboBox_tri_f);

        pushButton_reset_filtres_f = new QPushButton(searchFrame_f);
        pushButton_reset_filtres_f->setObjectName("pushButton_reset_filtres_f");
        pushButton_reset_filtres_f->setMinimumSize(QSize(38, 38));
        pushButton_reset_filtres_f->setMaximumSize(QSize(38, 38));

        searchLayout_f->addWidget(pushButton_reset_filtres_f);


        centerPanelLayout_f->addWidget(searchFrame_f);

        groupBox_liste_f = new QGroupBox(centerPanel_f);
        groupBox_liste_f->setObjectName("groupBox_liste_f");
        listeLayout_f = new QVBoxLayout(groupBox_liste_f);
        listeLayout_f->setSpacing(8);
        listeLayout_f->setObjectName("listeLayout_f");
        listeLayout_f->setContentsMargins(10, 10, 10, 10);
        tableWidget_transactions_f = new QTableWidget(groupBox_liste_f);
        if (tableWidget_transactions_f->columnCount() < 9)
            tableWidget_transactions_f->setColumnCount(9);
        QTableWidgetItem *__qtablewidgetitem37 = new QTableWidgetItem();
        tableWidget_transactions_f->setHorizontalHeaderItem(0, __qtablewidgetitem37);
        QTableWidgetItem *__qtablewidgetitem38 = new QTableWidgetItem();
        tableWidget_transactions_f->setHorizontalHeaderItem(1, __qtablewidgetitem38);
        QTableWidgetItem *__qtablewidgetitem39 = new QTableWidgetItem();
        tableWidget_transactions_f->setHorizontalHeaderItem(2, __qtablewidgetitem39);
        QTableWidgetItem *__qtablewidgetitem40 = new QTableWidgetItem();
        tableWidget_transactions_f->setHorizontalHeaderItem(3, __qtablewidgetitem40);
        QTableWidgetItem *__qtablewidgetitem41 = new QTableWidgetItem();
        tableWidget_transactions_f->setHorizontalHeaderItem(4, __qtablewidgetitem41);
        QTableWidgetItem *__qtablewidgetitem42 = new QTableWidgetItem();
        tableWidget_transactions_f->setHorizontalHeaderItem(5, __qtablewidgetitem42);
        QTableWidgetItem *__qtablewidgetitem43 = new QTableWidgetItem();
        tableWidget_transactions_f->setHorizontalHeaderItem(6, __qtablewidgetitem43);
        QTableWidgetItem *__qtablewidgetitem44 = new QTableWidgetItem();
        tableWidget_transactions_f->setHorizontalHeaderItem(7, __qtablewidgetitem44);
        QTableWidgetItem *__qtablewidgetitem45 = new QTableWidgetItem();
        tableWidget_transactions_f->setHorizontalHeaderItem(8, __qtablewidgetitem45);
        tableWidget_transactions_f->setObjectName("tableWidget_transactions_f");
        tableWidget_transactions_f->setAlternatingRowColors(true);
        tableWidget_transactions_f->setSelectionMode(QAbstractItemView::SelectionMode::SingleSelection);
        tableWidget_transactions_f->setSelectionBehavior(QAbstractItemView::SelectionBehavior::SelectRows);
        tableWidget_transactions_f->setShowGrid(true);
        tableWidget_transactions_f->setRowCount(0);
        tableWidget_transactions_f->setColumnCount(9);

        listeLayout_f->addWidget(tableWidget_transactions_f);


        centerPanelLayout_f->addWidget(groupBox_liste_f);

        statsFrame_f = new QFrame(centerPanel_f);
        statsFrame_f->setObjectName("statsFrame_f");
        statsFrame_f->setMinimumSize(QSize(0, 72));
        statsFrame_f->setMaximumSize(QSize(16777215, 80));
        statsFrame_f->setFrameShape(QFrame::Shape::NoFrame);
        statsLayout_f = new QHBoxLayout(statsFrame_f);
        statsLayout_f->setSpacing(8);
        statsLayout_f->setObjectName("statsLayout_f");
        statsLayout_f->setContentsMargins(0, 0, 0, 0);
        statCard1_f = new QFrame(statsFrame_f);
        statCard1_f->setObjectName("statCard1_f");
        statCard1_f->setMinimumSize(QSize(110, 68));
        statCard1_f->setFrameShape(QFrame::Shape::Box);
        statCard1_f->setFrameShadow(QFrame::Shadow::Raised);
        statCard1Layout_f = new QVBoxLayout(statCard1_f);
        statCard1Layout_f->setSpacing(4);
        statCard1Layout_f->setObjectName("statCard1Layout_f");
        statCard1Layout_f->setContentsMargins(10, 10, 10, 10);
        label_total_count_f = new QLabel(statCard1_f);
        label_total_count_f->setObjectName("label_total_count_f");
        label_total_count_f->setAlignment(Qt::AlignmentFlag::AlignCenter);

        statCard1Layout_f->addWidget(label_total_count_f);

        label_total_text_f = new QLabel(statCard1_f);
        label_total_text_f->setObjectName("label_total_text_f");
        label_total_text_f->setAlignment(Qt::AlignmentFlag::AlignCenter);

        statCard1Layout_f->addWidget(label_total_text_f);


        statsLayout_f->addWidget(statCard1_f);

        statCard2_f = new QFrame(statsFrame_f);
        statCard2_f->setObjectName("statCard2_f");
        statCard2_f->setMinimumSize(QSize(110, 68));
        statCard2_f->setFrameShape(QFrame::Shape::Box);
        statCard2_f->setFrameShadow(QFrame::Shadow::Raised);
        statCard2Layout_f = new QVBoxLayout(statCard2_f);
        statCard2Layout_f->setSpacing(4);
        statCard2Layout_f->setObjectName("statCard2Layout_f");
        statCard2Layout_f->setContentsMargins(10, 10, 10, 10);
        label_recettes_value_f = new QLabel(statCard2_f);
        label_recettes_value_f->setObjectName("label_recettes_value_f");
        label_recettes_value_f->setAlignment(Qt::AlignmentFlag::AlignCenter);

        statCard2Layout_f->addWidget(label_recettes_value_f);

        label_recettes_text_f = new QLabel(statCard2_f);
        label_recettes_text_f->setObjectName("label_recettes_text_f");
        label_recettes_text_f->setAlignment(Qt::AlignmentFlag::AlignCenter);

        statCard2Layout_f->addWidget(label_recettes_text_f);


        statsLayout_f->addWidget(statCard2_f);

        statCard3_f = new QFrame(statsFrame_f);
        statCard3_f->setObjectName("statCard3_f");
        statCard3_f->setMinimumSize(QSize(110, 68));
        statCard3_f->setFrameShape(QFrame::Shape::Box);
        statCard3_f->setFrameShadow(QFrame::Shadow::Raised);
        statCard3Layout_f = new QVBoxLayout(statCard3_f);
        statCard3Layout_f->setSpacing(4);
        statCard3Layout_f->setObjectName("statCard3Layout_f");
        statCard3Layout_f->setContentsMargins(10, 10, 10, 10);
        label_depenses_value_f = new QLabel(statCard3_f);
        label_depenses_value_f->setObjectName("label_depenses_value_f");
        label_depenses_value_f->setAlignment(Qt::AlignmentFlag::AlignCenter);

        statCard3Layout_f->addWidget(label_depenses_value_f);

        label_depenses_text_f = new QLabel(statCard3_f);
        label_depenses_text_f->setObjectName("label_depenses_text_f");
        label_depenses_text_f->setAlignment(Qt::AlignmentFlag::AlignCenter);

        statCard3Layout_f->addWidget(label_depenses_text_f);


        statsLayout_f->addWidget(statCard3_f);

        statCard4_f = new QFrame(statsFrame_f);
        statCard4_f->setObjectName("statCard4_f");
        statCard4_f->setMinimumSize(QSize(110, 68));
        statCard4_f->setFrameShape(QFrame::Shape::Box);
        statCard4_f->setFrameShadow(QFrame::Shadow::Raised);
        statCard4Layout_f = new QVBoxLayout(statCard4_f);
        statCard4Layout_f->setSpacing(4);
        statCard4Layout_f->setObjectName("statCard4Layout_f");
        statCard4Layout_f->setContentsMargins(10, 10, 10, 10);
        label_balance_value_f = new QLabel(statCard4_f);
        label_balance_value_f->setObjectName("label_balance_value_f");
        label_balance_value_f->setAlignment(Qt::AlignmentFlag::AlignCenter);

        statCard4Layout_f->addWidget(label_balance_value_f);

        label_balance_text_f = new QLabel(statCard4_f);
        label_balance_text_f->setObjectName("label_balance_text_f");
        label_balance_text_f->setAlignment(Qt::AlignmentFlag::AlignCenter);

        statCard4Layout_f->addWidget(label_balance_text_f);


        statsLayout_f->addWidget(statCard4_f);

        horizontalSpacer_stats_f = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        statsLayout_f->addItem(horizontalSpacer_stats_f);

        pushButton_archiver_f = new QPushButton(statsFrame_f);
        pushButton_archiver_f->setObjectName("pushButton_archiver_f");

        statsLayout_f->addWidget(pushButton_archiver_f);

        pushButton_exporter_pdf_f = new QPushButton(statsFrame_f);
        pushButton_exporter_pdf_f->setObjectName("pushButton_exporter_pdf_f");
        pushButton_exporter_pdf_f->setMinimumSize(QSize(130, 0));

        statsLayout_f->addWidget(pushButton_exporter_pdf_f);

        pushButton_statistiques_f = new QPushButton(statsFrame_f);
        pushButton_statistiques_f->setObjectName("pushButton_statistiques_f");
        pushButton_statistiques_f->setMinimumSize(QSize(130, 0));

        statsLayout_f->addWidget(pushButton_statistiques_f);


        centerPanelLayout_f->addWidget(statsFrame_f);


        mainContentLayout_f->addWidget(centerPanel_f);

        mainContentLayout_f->setStretch(1, 1);

        verticalLayout_main_f->addLayout(mainContentLayout_f);

        stackedWidget->addWidget(page_finances);

        verticalLayout->addWidget(stackedWidget);

        employees->setCentralWidget(centralwidget);

        retranslateUi(employees);

        stackedWidget->setCurrentIndex(4);
        stackedWidgetMetiers->setCurrentIndex(0);


        QMetaObject::connectSlotsByName(employees);
    } // setupUi

    void retranslateUi(QMainWindow *employees)
    {
        employees->setWindowTitle(QCoreApplication::translate("employees", "Port Manager Pro - Syst\303\250me de Gestion", nullptr));
        label_login_title->setText(QCoreApplication::translate("employees", "Port Manager Pro", nullptr));
        label_login_subtitle->setText(QCoreApplication::translate("employees", "Connexion au Syst\303\250me", nullptr));
        label_cin_login->setText(QCoreApplication::translate("employees", "Num\303\251ro CIN", nullptr));
        lineEdit_cin_login->setPlaceholderText(QCoreApplication::translate("employees", "Entrez votre num\303\251ro CIN", nullptr));
        label_password_login->setText(QCoreApplication::translate("employees", "Mot de passe", nullptr));
        lineEdit_password_login->setPlaceholderText(QCoreApplication::translate("employees", "Entrez votre mot de passe", nullptr));
        pushButton_mot_de_passe_oublie->setText(QCoreApplication::translate("employees", "Mot de passe oubli\303\251 ?", nullptr));
        pushButton_connexion->setText(QCoreApplication::translate("employees", "SE CONNECTER", nullptr));
        pushButton_empreinte->setText(QCoreApplication::translate("employees", "\360\237\252\252 Se connecter par Empreinte", nullptr));
        label_captcha_title->setText(QCoreApplication::translate("employees", "Code de v\303\251rification *", nullptr));
        label_captcha_image->setText(QString());
        pushButton_refresh_captcha->setText(QCoreApplication::translate("employees", "\360\237\224\204", nullptr));
        lineEdit_captcha_input->setPlaceholderText(QCoreApplication::translate("employees", "Entrez le code ci-dessus", nullptr));
        pushButton_creer_compte->setText(QCoreApplication::translate("employees", "\342\234\250 Cr\303\251er un Nouveau Compte", nullptr));
        label_create_title->setText(QCoreApplication::translate("employees", "\342\234\250 Cr\303\251er un Nouveau Compte", nullptr));
        label_create_subtitle->setText(QCoreApplication::translate("employees", "Remplissez tous les champs pour cr\303\251er votre acc\303\250s", nullptr));
        label_cin_create->setText(QCoreApplication::translate("employees", "Num\303\251ro CIN *", nullptr));
        lineEdit_cin_create->setPlaceholderText(QCoreApplication::translate("employees", "Entrez votre num\303\251ro CIN (8 chiffres min.)", nullptr));
        label_role_create->setText(QCoreApplication::translate("employees", "R\303\264le *", nullptr));
        comboBox_role_create->setItemText(0, QCoreApplication::translate("employees", "Administrateur RH", nullptr));
        comboBox_role_create->setItemText(1, QCoreApplication::translate("employees", "Manager", nullptr));
        comboBox_role_create->setItemText(2, QCoreApplication::translate("employees", "Technicien", nullptr));
        comboBox_role_create->setItemText(3, QCoreApplication::translate("employees", "Comptable", nullptr));
        comboBox_role_create->setItemText(4, QCoreApplication::translate("employees", "Superviseur", nullptr));

        label_password_create->setText(QCoreApplication::translate("employees", "Mot de passe * (6 caract\303\250res min.)", nullptr));
        lineEdit_password_create->setPlaceholderText(QCoreApplication::translate("employees", "Choisissez un mot de passe", nullptr));
        label_confirm_password_create->setText(QCoreApplication::translate("employees", "Confirmer le mot de passe *", nullptr));
        lineEdit_confirm_password_create->setPlaceholderText(QCoreApplication::translate("employees", "Confirmez votre mot de passe", nullptr));
        label_security_hint_create->setText(QCoreApplication::translate("employees", "\360\237\224\222 Questions de s\303\251curit\303\251 (pour la r\303\251cup\303\251ration du mot de passe)", nullptr));
        label_q1_create->setText(QCoreApplication::translate("employees", "Q1 \342\200\224 Quel est votre poste ? *", nullptr));
        lineEdit_reponse1_create->setPlaceholderText(QCoreApplication::translate("employees", "Votre r\303\251ponse", nullptr));
        label_q2_create->setText(QCoreApplication::translate("employees", "Q2 \342\200\224 Quel est votre nom complet ? *", nullptr));
        lineEdit_reponse2_create->setPlaceholderText(QCoreApplication::translate("employees", "Votre r\303\251ponse", nullptr));
        label_q3_create->setText(QCoreApplication::translate("employees", "Q3 \342\200\224 Quelle est votre adresse ? *", nullptr));
        lineEdit_reponse3_create->setPlaceholderText(QCoreApplication::translate("employees", "Votre r\303\251ponse", nullptr));
        pushButton_save_account->setText(QCoreApplication::translate("employees", "\342\234\205 CR\303\211ER LE COMPTE", nullptr));
        pushButton_retour_login_create->setText(QCoreApplication::translate("employees", "\342\206\251\357\270\217 Retour \303\240 la connexion", nullptr));
        label_recovery_title->setText(QCoreApplication::translate("employees", "R\303\251cup\303\251ration du Mot de Passe", nullptr));
        label_recovery_subtitle->setText(QCoreApplication::translate("employees", "R\303\251pondez aux questions de s\303\251curit\303\251", nullptr));
        label_cin_recovery->setText(QCoreApplication::translate("employees", "Num\303\251ro CIN", nullptr));
        lineEdit_cin_recovery->setPlaceholderText(QCoreApplication::translate("employees", "Entrez votre num\303\251ro CIN", nullptr));
        label_question1->setText(QCoreApplication::translate("employees", "Question 1: Quel est votre poste ?", nullptr));
        lineEdit_reponse1->setPlaceholderText(QCoreApplication::translate("employees", "Votre r\303\251ponse", nullptr));
        label_question2->setText(QCoreApplication::translate("employees", "Question 2: Quel est votre nom complet ?", nullptr));
        lineEdit_reponse2->setPlaceholderText(QCoreApplication::translate("employees", "Votre r\303\251ponse", nullptr));
        label_question3->setText(QCoreApplication::translate("employees", "Question 3: Quel est votre adresse ?", nullptr));
        lineEdit_reponse3->setPlaceholderText(QCoreApplication::translate("employees", "Votre r\303\251ponse", nullptr));
        pushButton_verifier_reponses->setText(QCoreApplication::translate("employees", "V\303\211RIFIER LES R\303\211PONSES", nullptr));
        pushButton_retour_login->setText(QCoreApplication::translate("employees", "Retour \303\240 la connexion", nullptr));
        label_logo->setText(QCoreApplication::translate("employees", "\342\232\223", nullptr));
        label_title->setText(QCoreApplication::translate("employees", "Port Manager Pro", nullptr));
        label_subtitle->setText(QCoreApplication::translate("employees", "SYST\303\210ME DE GESTION MARITIME", nullptr));
        label_user_info->setText(QCoreApplication::translate("employees", "\360\237\221\244 Administrateur RH", nullptr));
        label_date_info->setText(QCoreApplication::translate("employees", "\360\237\223\205 Mardi 05 F\303\251vrier 2026", nullptr));
        pushButton_deconnexion->setText(QCoreApplication::translate("employees", "D\303\251connexion", nullptr));
        pushButton_nav_bateaux->setText(QCoreApplication::translate("employees", "\360\237\232\242 Bateaux", nullptr));
        pushButton_nav_pecheurs->setText(QCoreApplication::translate("employees", "\360\237\216\243 P\303\252cheurs", nullptr));
        pushButton_nav_factures->setText(QCoreApplication::translate("employees", "\360\237\222\260 Factures", nullptr));
        pushButton_nav_captures->setText(QCoreApplication::translate("employees", "\360\237\220\237 Captures", nullptr));
        pushButton_nav_employes->setText(QCoreApplication::translate("employees", "\360\237\221\245 Employ\303\251s", nullptr));
        pushButton_nav_parkings->setText(QCoreApplication::translate("employees", "\360\237\205\277\357\270\217 Parkings", nullptr));
        groupBox_ajout->setTitle(QCoreApplication::translate("employees", "\342\236\225 Ajouter un Nouvel Employ\303\251", nullptr));
        label_nom_complet_ajout->setText(QCoreApplication::translate("employees", "Nom Complet *", nullptr));
        lineEdit_nom_complet_ajout->setPlaceholderText(QCoreApplication::translate("employees", "Ex: Mohamed BENALI", nullptr));
        label_date_naissance_ajout->setText(QCoreApplication::translate("employees", "Date de Naissance *", nullptr));
        dateEdit_date_naissance_ajout->setDisplayFormat(QCoreApplication::translate("employees", "dd/MM/yyyy", nullptr));
        label_cin_ajout->setText(QCoreApplication::translate("employees", "Num\303\251ro CIN *", nullptr));
        lineEdit_cin_ajout->setPlaceholderText(QCoreApplication::translate("employees", "Ex: 12345678", nullptr));
        label_poste_ajout->setText(QCoreApplication::translate("employees", "Poste *", nullptr));
        comboBox_poste_ajout->setItemText(0, QCoreApplication::translate("employees", "Manager", nullptr));
        comboBox_poste_ajout->setItemText(1, QCoreApplication::translate("employees", "D\303\251veloppeur", nullptr));
        comboBox_poste_ajout->setItemText(2, QCoreApplication::translate("employees", "Comptable", nullptr));
        comboBox_poste_ajout->setItemText(3, QCoreApplication::translate("employees", "Technicien", nullptr));
        comboBox_poste_ajout->setItemText(4, QCoreApplication::translate("employees", "Administratif", nullptr));

        label_statut_ajout->setText(QCoreApplication::translate("employees", "Statut *", nullptr));
        comboBox_statut_ajout->setItemText(0, QCoreApplication::translate("employees", "Actif", nullptr));
        comboBox_statut_ajout->setItemText(1, QCoreApplication::translate("employees", "En_cong\303\251", nullptr));
        comboBox_statut_ajout->setItemText(2, QCoreApplication::translate("employees", "Suspendu", nullptr));

        label_telephone_ajout->setText(QCoreApplication::translate("employees", "T\303\251l\303\251phone *", nullptr));
        lineEdit_telephone_ajout->setPlaceholderText(QCoreApplication::translate("employees", "Ex: +216 20 123 456", nullptr));
        label_adresse_ajout->setText(QCoreApplication::translate("employees", "Adresse", nullptr));
        lineEdit_adresse_ajout->setPlaceholderText(QCoreApplication::translate("employees", "Ex: 15 Rue des Oliviers, Tunis", nullptr));
        label_salaire_ajout->setText(QCoreApplication::translate("employees", "Salaire (DT) *", nullptr));
        doubleSpinBox_salaire_ajout->setSuffix(QCoreApplication::translate("employees", " DT", nullptr));
        pushButton_ajouter->setText(QCoreApplication::translate("employees", "\342\234\205 Enregistrer l'Employ\303\251", nullptr));
        pushButton_modifier->setText(QCoreApplication::translate("employees", "\360\237\222\276 Sauvegarder Modifications", nullptr));
        pushButton_supprimer->setText(QCoreApplication::translate("employees", "\360\237\227\221\357\270\217 Supprimer l'Employ\303\251", nullptr));
        pushButton_annuler->setText(QCoreApplication::translate("employees", "\342\206\251\357\270\217 Annuler", nullptr));
        lineEdit_recherche->setPlaceholderText(QCoreApplication::translate("employees", "\360\237\224\215 Rechercher un employ\303\251...", nullptr));
        comboBox_tri->setItemText(0, QCoreApplication::translate("employees", "\360\237\223\212 Trier: Nom (A \342\206\222 Z)", nullptr));
        comboBox_tri->setItemText(1, QCoreApplication::translate("employees", "\360\237\223\212 Trier: Nom (Z \342\206\222 A)", nullptr));
        comboBox_tri->setItemText(2, QCoreApplication::translate("employees", "\360\237\223\205 Trier: Date Naissance", nullptr));
        comboBox_tri->setItemText(3, QCoreApplication::translate("employees", "\360\237\222\260 Trier: Salaire", nullptr));
        comboBox_tri->setItemText(4, QCoreApplication::translate("employees", "\342\234\205 Trier: Statut", nullptr));

        pushButton_reset_filtres->setText(QCoreApplication::translate("employees", "\360\237\224\204", nullptr));
        groupBox_liste->setTitle(QCoreApplication::translate("employees", "\360\237\223\213 Liste des Employ\303\251s", nullptr));
        QTableWidgetItem *___qtablewidgetitem = tableWidget_employes->horizontalHeaderItem(0);
        ___qtablewidgetitem->setText(QCoreApplication::translate("employees", "ID", nullptr));
        QTableWidgetItem *___qtablewidgetitem1 = tableWidget_employes->horizontalHeaderItem(1);
        ___qtablewidgetitem1->setText(QCoreApplication::translate("employees", "Nom Complet", nullptr));
        QTableWidgetItem *___qtablewidgetitem2 = tableWidget_employes->horizontalHeaderItem(2);
        ___qtablewidgetitem2->setText(QCoreApplication::translate("employees", "Date Naissance", nullptr));
        QTableWidgetItem *___qtablewidgetitem3 = tableWidget_employes->horizontalHeaderItem(3);
        ___qtablewidgetitem3->setText(QCoreApplication::translate("employees", "CIN", nullptr));
        QTableWidgetItem *___qtablewidgetitem4 = tableWidget_employes->horizontalHeaderItem(4);
        ___qtablewidgetitem4->setText(QCoreApplication::translate("employees", "Poste", nullptr));
        QTableWidgetItem *___qtablewidgetitem5 = tableWidget_employes->horizontalHeaderItem(5);
        ___qtablewidgetitem5->setText(QCoreApplication::translate("employees", "Statut", nullptr));
        QTableWidgetItem *___qtablewidgetitem6 = tableWidget_employes->horizontalHeaderItem(6);
        ___qtablewidgetitem6->setText(QCoreApplication::translate("employees", "T\303\251l\303\251phone", nullptr));
        QTableWidgetItem *___qtablewidgetitem7 = tableWidget_employes->horizontalHeaderItem(7);
        ___qtablewidgetitem7->setText(QCoreApplication::translate("employees", "Adresse", nullptr));
        QTableWidgetItem *___qtablewidgetitem8 = tableWidget_employes->horizontalHeaderItem(8);
        ___qtablewidgetitem8->setText(QCoreApplication::translate("employees", "Salaire", nullptr));
        label_total_count->setText(QCoreApplication::translate("employees", "0", nullptr));
        label_total_text->setText(QCoreApplication::translate("employees", "TOTAL", nullptr));
        label_actifs_count->setText(QCoreApplication::translate("employees", "0", nullptr));
        label_actifs_text->setText(QCoreApplication::translate("employees", "ACTIFS", nullptr));
        label_conge_count->setText(QCoreApplication::translate("employees", "0", nullptr));
        label_conge_text->setText(QCoreApplication::translate("employees", "EN CONG\303\211", nullptr));
        label_suspendus_count->setText(QCoreApplication::translate("employees", "0", nullptr));
        label_suspendus_text->setText(QCoreApplication::translate("employees", "SUSPENDUS", nullptr));
        pushButton_exporter->setText(QCoreApplication::translate("employees", "\360\237\223\204 Exporter PDF", nullptr));
        pushButton_statistiques->setText(QCoreApplication::translate("employees", "\360\237\223\212 Statistiques", nullptr));
        label_logo_b->setText(QCoreApplication::translate("employees", "\360\237\232\242", nullptr));
        label_title_b->setText(QCoreApplication::translate("employees", "Port Manager Pro", nullptr));
        label_subtitle_b->setText(QCoreApplication::translate("employees", "SYST\303\210ME DE GESTION MARITIME", nullptr));
#if QT_CONFIG(tooltip)
        pushButton_fullscreen->setToolTip(QCoreApplication::translate("employees", "Plein \303\251cran (F11)", nullptr));
#endif // QT_CONFIG(tooltip)
        pushButton_fullscreen->setText(QCoreApplication::translate("employees", "\342\233\266", nullptr));
        label_user_info_b->setText(QCoreApplication::translate("employees", "\360\237\221\244 Administrateur", nullptr));
        label_date_info_b->setText(QCoreApplication::translate("employees", "\360\237\223\205 Mardi 05 F\303\251vrier 2026", nullptr));
        pushButton_nav_bateaux_b->setText(QCoreApplication::translate("employees", "\360\237\232\242 Bateaux", nullptr));
        pushButton_nav_pecheurs_b->setText(QCoreApplication::translate("employees", "\360\237\216\243 P\303\252cheurs", nullptr));
        pushButton_nav_factures_b->setText(QCoreApplication::translate("employees", "\360\237\222\260 Factures", nullptr));
        pushButton_nav_captures_b->setText(QCoreApplication::translate("employees", "\360\237\220\237 Captures", nullptr));
        pushButton_nav_employes_b->setText(QCoreApplication::translate("employees", "\360\237\221\245 Employ\303\251s", nullptr));
        pushButton_nav_parkings_b->setText(QCoreApplication::translate("employees", "\360\237\205\277\357\270\217 Parkings", nullptr));
        groupBox_ajout_b->setTitle(QCoreApplication::translate("employees", "\342\236\225 Ajouter un Nouveau Bateau", nullptr));
        label_nom_ajout->setText(QCoreApplication::translate("employees", "Nom du Bateau", nullptr));
        lineEdit_nom_ajout->setPlaceholderText(QCoreApplication::translate("employees", "Ex: Neptune VII", nullptr));
        label_type_ajout->setText(QCoreApplication::translate("employees", "Type de Bateau", nullptr));
        comboBox_type_ajout->setItemText(0, QCoreApplication::translate("employees", "Chalutier", nullptr));
        comboBox_type_ajout->setItemText(1, QCoreApplication::translate("employees", "Fileyeur", nullptr));
        comboBox_type_ajout->setItemText(2, QCoreApplication::translate("employees", "Palangrier", nullptr));
        comboBox_type_ajout->setItemText(3, QCoreApplication::translate("employees", "Senneur", nullptr));
        comboBox_type_ajout->setItemText(4, QCoreApplication::translate("employees", "Caseyeur", nullptr));
        comboBox_type_ajout->setItemText(5, QCoreApplication::translate("employees", "Dragueur", nullptr));
        comboBox_type_ajout->setItemText(6, QCoreApplication::translate("employees", "Autre", nullptr));

        label_capacite_ajout->setText(QCoreApplication::translate("employees", "Capacit\303\251 (kg)", nullptr));
        lineEdit_capacite_ajout->setPlaceholderText(QCoreApplication::translate("employees", "Ex: 5000", nullptr));
        label_poids_ajout->setText(QCoreApplication::translate("employees", "Poids (g)", nullptr));
        lineEdit_poids_ajout->setPlaceholderText(QCoreApplication::translate("employees", "Cliquez pour mesurer", nullptr));
        label_temperature_moteur->setText(QCoreApplication::translate("employees", "Temp\303\251rature moteur (\302\260C)", nullptr));
        label_pression_huile->setText(QCoreApplication::translate("employees", "Pression huile", nullptr));
        label_date_ajout->setText(QCoreApplication::translate("employees", "Date d'Acquisition", nullptr));
        dateEdit_acquisition_ajout->setDisplayFormat(QCoreApplication::translate("employees", "dd/MM/yyyy", nullptr));
        label_statut_ajout_b->setText(QCoreApplication::translate("employees", "Statut d'Activit\303\251", nullptr));
        comboBox_statut_ajout_b->setItemText(0, QCoreApplication::translate("employees", "\342\234\205 Actif", nullptr));
        comboBox_statut_ajout_b->setItemText(1, QCoreApplication::translate("employees", "\342\232\223 En mer", nullptr));
        comboBox_statut_ajout_b->setItemText(2, QCoreApplication::translate("employees", "\360\237\224\247 En maintenance", nullptr));
        comboBox_statut_ajout_b->setItemText(3, QCoreApplication::translate("employees", "\342\233\224 Inactif", nullptr));

        pushButton_ajouter_b->setText(QCoreApplication::translate("employees", "\342\234\205 Enregistrer le Bateau", nullptr));
        pushButton_annuler_b->setText(QCoreApplication::translate("employees", "\342\206\251\357\270\217 Annuler", nullptr));
        pushButton_supprimer_b->setText(QCoreApplication::translate("employees", "\360\237\227\221\357\270\217 Supprimer D\303\251finitivement", nullptr));
        lineEdit_recherche_b->setPlaceholderText(QCoreApplication::translate("employees", "\360\237\224\215 Rechercher un bateau (Nom, Propri\303\251taire...)", nullptr));
        comboBox_tri_b->setItemText(0, QCoreApplication::translate("employees", "\360\237\223\212 Trier: Nom (A \342\206\222 Z)", nullptr));
        comboBox_tri_b->setItemText(1, QCoreApplication::translate("employees", "\360\237\223\212 Trier: Nom (Z \342\206\222 A)", nullptr));
        comboBox_tri_b->setItemText(2, QCoreApplication::translate("employees", "\360\237\223\210 Trier: Capacit\303\251 \342\206\221", nullptr));
        comboBox_tri_b->setItemText(3, QCoreApplication::translate("employees", "\360\237\223\211 Trier: Capacit\303\251 \342\206\223", nullptr));
        comboBox_tri_b->setItemText(4, QCoreApplication::translate("employees", "\360\237\223\205 Trier: Date Acquisition \342\206\221", nullptr));
        comboBox_tri_b->setItemText(5, QCoreApplication::translate("employees", "\360\237\223\205 Trier: Date Acquisition \342\206\223", nullptr));
        comboBox_tri_b->setItemText(6, QCoreApplication::translate("employees", "\342\234\205 Trier: Statut", nullptr));

#if QT_CONFIG(tooltip)
        pushButton_reset_filtres_b->setToolTip(QCoreApplication::translate("employees", "R\303\251initialiser les filtres", nullptr));
#endif // QT_CONFIG(tooltip)
        pushButton_reset_filtres_b->setText(QCoreApplication::translate("employees", "\360\237\224\204", nullptr));
        groupBox_liste_b->setTitle(QCoreApplication::translate("employees", "\360\237\223\213 Liste des Bateaux Enregistr\303\251s", nullptr));
        QTableWidgetItem *___qtablewidgetitem9 = tableWidget_bateaux->horizontalHeaderItem(0);
        ___qtablewidgetitem9->setText(QCoreApplication::translate("employees", "ID", nullptr));
        QTableWidgetItem *___qtablewidgetitem10 = tableWidget_bateaux->horizontalHeaderItem(1);
        ___qtablewidgetitem10->setText(QCoreApplication::translate("employees", "Nom", nullptr));
        QTableWidgetItem *___qtablewidgetitem11 = tableWidget_bateaux->horizontalHeaderItem(2);
        ___qtablewidgetitem11->setText(QCoreApplication::translate("employees", "Type", nullptr));
        QTableWidgetItem *___qtablewidgetitem12 = tableWidget_bateaux->horizontalHeaderItem(3);
        ___qtablewidgetitem12->setText(QCoreApplication::translate("employees", "Capacit\303\251 (kg)", nullptr));
        QTableWidgetItem *___qtablewidgetitem13 = tableWidget_bateaux->horizontalHeaderItem(4);
        ___qtablewidgetitem13->setText(QCoreApplication::translate("employees", "Date Acquisition", nullptr));
        QTableWidgetItem *___qtablewidgetitem14 = tableWidget_bateaux->horizontalHeaderItem(5);
        ___qtablewidgetitem14->setText(QCoreApplication::translate("employees", "Statut", nullptr));
        QTableWidgetItem *___qtablewidgetitem15 = tableWidget_bateaux->horizontalHeaderItem(6);
        ___qtablewidgetitem15->setText(QCoreApplication::translate("employees", "Actions", nullptr));
        labelChecklistTitre->setStyleSheet(QCoreApplication::translate("employees", "font-size: 20px; font-weight: bold; color: #2E8BC0; padding: 12px; background: #F0F7FA; border-radius: 10px;", nullptr));
        labelChecklistTitre->setText(QCoreApplication::translate("employees", "\360\237\223\213 CHECKLIST : [NOM DU BATEAU]", nullptr));
        listWidgetChecklist->setStyleSheet(QCoreApplication::translate("employees", "QListWidget { font-size: 20px; border: 2px solid #D4E7F0; border-radius: 8px; padding: 8px; background-color: white; } QListWidget::item { padding: 8px 5px; border-bottom: 1px solid #F0F7FA; }", nullptr));
        btnChecklistToutCocher->setStyleSheet(QCoreApplication::translate("employees", "QPushButton { background: qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 #27AE60, stop:1 #219653); color: white; border-radius: 6px; font-weight: bold; font-size: 14px; padding: 8px 16px; } QPushButton:hover { background: qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 #2ECC71, stop:1 #27AE60); }", nullptr));
        btnChecklistToutCocher->setText(QCoreApplication::translate("employees", "\342\234\223 Tout cocher", nullptr));
        btnChecklistRetour->setStyleSheet(QCoreApplication::translate("employees", "QPushButton { background: qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 #E74C3C, stop:1 #C0392B); color: white; border-radius: 6px; font-weight: bold; font-size: 14px; padding: 8px 16px; } QPushButton:hover { background: qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 #EC7063, stop:1 #E74C3C); }", nullptr));
        btnChecklistRetour->setText(QCoreApplication::translate("employees", "\342\206\220 Retour", nullptr));
        groupBoxFacteurs->setTitle(QCoreApplication::translate("employees", "\360\237\223\213 FACTEURS DE RISQUE", nullptr));
        labelPredictionTitre->setText(QCoreApplication::translate("employees", "\360\237\224\256 PR\303\211DICTION : [NOM DU BATEAU]", nullptr));
        progressBarRisque->setFormat(QCoreApplication::translate("employees", "%p%", nullptr));
        btnPredictionRetour->setStyleSheet(QCoreApplication::translate("employees", "QPushButton { background: qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 #E74C3C, stop:1 #C0392B); color: white; border-radius: 10px; font-weight: bold; font-size: 16px; padding: 12px; margin-top: 10px; } QPushButton:hover { background: qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 #EC7063, stop:1 #E74C3C); }", nullptr));
        btnPredictionRetour->setText(QCoreApplication::translate("employees", "\342\206\220 Retour au tableau", nullptr));
        label_total_count_b->setText(QCoreApplication::translate("employees", "0", nullptr));
        label_total_text_b->setText(QCoreApplication::translate("employees", "TOTAL BATEAUX", nullptr));
        label_actifs_count_b->setText(QCoreApplication::translate("employees", "0", nullptr));
        label_actifs_text_b->setText(QCoreApplication::translate("employees", "ACTIFS", nullptr));
        label_enmer_count->setText(QCoreApplication::translate("employees", "0", nullptr));
        label_enmer_text->setText(QCoreApplication::translate("employees", "EN MER", nullptr));
        label_maintenance_count->setText(QCoreApplication::translate("employees", "0", nullptr));
        label_maintenance_text->setText(QCoreApplication::translate("employees", "MAINTENANCE", nullptr));
        pushButton_exporter_b->setText(QCoreApplication::translate("employees", "\360\237\223\204 Exporter PDF", nullptr));
        pushButton_statistiques_b->setText(QCoreApplication::translate("employees", "\360\237\223\212 Statistiques", nullptr));
        label_logo_p->setText(QCoreApplication::translate("employees", "\342\232\223", nullptr));
        label_title_p->setText(QCoreApplication::translate("employees", "Port Manager Pro", nullptr));
        label_subtitle_p->setText(QCoreApplication::translate("employees", "SYST\303\210ME DE GESTION MARITIME", nullptr));
        pushButton_weather_alert_p->setText(QCoreApplication::translate("employees", "\360\237\214\246 Alerte M\303\251t\303\251o", nullptr));
        pushButton_enroll_face_p->setText(QCoreApplication::translate("employees", "\360\237\223\267 Enregistrer le visage", nullptr));
        pushButton_face_auth_p->setText(QCoreApplication::translate("employees", "Contr\303\264le d'acc\303\250s", nullptr));
        pushButton_arduino_scenario_p->setText(QCoreApplication::translate("employees", "RFID Arduino", nullptr));
#if QT_CONFIG(tooltip)
        pushButton_fullscreen_p->setToolTip(QCoreApplication::translate("employees", "Plein \303\251cran (F11)", nullptr));
#endif // QT_CONFIG(tooltip)
        pushButton_fullscreen_p->setText(QCoreApplication::translate("employees", "\342\233\266", nullptr));
        label_user_info_p->setText(QCoreApplication::translate("employees", "\360\237\221\244 Administrateur", nullptr));
        label_date_info_p->setText(QCoreApplication::translate("employees", "\360\237\223\205 Mardi 05 F\303\251vrier 2026", nullptr));
        pushButton_nav_bateaux_p->setText(QCoreApplication::translate("employees", "\360\237\232\242 Bateaux", nullptr));
        pushButton_nav_pecheurs_p->setText(QCoreApplication::translate("employees", "\360\237\216\243 P\303\252cheurs", nullptr));
        pushButton_nav_factures_p->setText(QCoreApplication::translate("employees", "\360\237\222\260 Factures", nullptr));
        pushButton_nav_captures_p->setText(QCoreApplication::translate("employees", "\360\237\220\237 Captures", nullptr));
        pushButton_nav_employes_p->setText(QCoreApplication::translate("employees", "\360\237\221\245 Employ\303\251s", nullptr));
        pushButton_nav_parkings_p->setText(QCoreApplication::translate("employees", "\360\237\205\277\357\270\217 Parkings", nullptr));
        groupBox_ajout_p->setTitle(QCoreApplication::translate("employees", "\342\236\225 Ajouter un Nouveau P\303\252cheur", nullptr));
        label_nom_ajout_p->setText(QCoreApplication::translate("employees", "Nom de Famille", nullptr));
        lineEdit_nom_ajout_p->setPlaceholderText(QCoreApplication::translate("employees", "Ex: BENALI", nullptr));
        label_prenom_ajout_p->setText(QCoreApplication::translate("employees", "Pr\303\251nom", nullptr));
        lineEdit_prenom_ajout_p->setPlaceholderText(QCoreApplication::translate("employees", "Ex: Mohamed", nullptr));
        label_cin_ajout_p->setText(QCoreApplication::translate("employees", "Num\303\251ro CIN", nullptr));
        lineEdit_cin_ajout_p->setPlaceholderText(QCoreApplication::translate("employees", "Ex: 12345678", nullptr));
        label_telephone_ajout_p->setText(QCoreApplication::translate("employees", "T\303\251l\303\251phone", nullptr));
        lineEdit_telephone_ajout_p->setPlaceholderText(QCoreApplication::translate("employees", "Ex: +216 20 123 456", nullptr));
        label_licence_ajout_p->setText(QCoreApplication::translate("employees", "N\302\260 Licence de P\303\252che", nullptr));
        lineEdit_licence_ajout_p->setPlaceholderText(QCoreApplication::translate("employees", "Ex: LIC-2026-001", nullptr));
        label_expiration_ajout_p->setText(QCoreApplication::translate("employees", "Date d'Expiration Licence", nullptr));
        dateEdit_expiration_ajout_p->setDisplayFormat(QCoreApplication::translate("employees", "dd/MM/yyyy", nullptr));
        label_statut_ajout_p->setText(QCoreApplication::translate("employees", "Statut d'Activit\303\251", nullptr));
        comboBox_statut_ajout_p->setItemText(0, QCoreApplication::translate("employees", "\342\234\205 Actif", nullptr));
        comboBox_statut_ajout_p->setItemText(1, QCoreApplication::translate("employees", "\342\233\224 Inactif", nullptr));

        pushButton_ajouter_p->setText(QCoreApplication::translate("employees", "\342\234\205 Enregistrer le P\303\252cheur", nullptr));
        pushButton_renouveler_p->setText(QCoreApplication::translate("employees", "\360\237\224\204 Renouveler la Licence", nullptr));
        pushButton_supprimer_p->setText(QCoreApplication::translate("employees", "\360\237\227\221\357\270\217 Supprimer D\303\251finitivement", nullptr));
        pushButton_modifier_p->setText(QCoreApplication::translate("employees", "\342\206\251\357\270\217 Annuler", nullptr));
        lineEdit_recherche_p->setPlaceholderText(QCoreApplication::translate("employees", "\360\237\224\215 Rechercher un p\303\252cheur (Nom, CIN, Licence, T\303\251l\303\251phone...)", nullptr));
        comboBox_tri_p->setItemText(0, QCoreApplication::translate("employees", "\360\237\223\212 Trier: Nom (A \342\206\222 Z)", nullptr));
        comboBox_tri_p->setItemText(1, QCoreApplication::translate("employees", "\360\237\223\212 Trier: Nom (Z \342\206\222 A)", nullptr));
        comboBox_tri_p->setItemText(2, QCoreApplication::translate("employees", "\360\237\223\205 Trier: Date Expiration \342\206\221", nullptr));
        comboBox_tri_p->setItemText(3, QCoreApplication::translate("employees", "\360\237\223\205 Trier: Date Expiration \342\206\223", nullptr));
        comboBox_tri_p->setItemText(4, QCoreApplication::translate("employees", "\342\234\205 Trier: Statut", nullptr));

#if QT_CONFIG(tooltip)
        pushButton_reset_filtres_p->setToolTip(QCoreApplication::translate("employees", "R\303\251initialiser les filtres", nullptr));
#endif // QT_CONFIG(tooltip)
        pushButton_reset_filtres_p->setText(QCoreApplication::translate("employees", "\360\237\224\204", nullptr));
        groupBox_liste_p->setTitle(QCoreApplication::translate("employees", "\360\237\223\213 Liste des P\303\252cheurs Enregistr\303\251s", nullptr));
        QTableWidgetItem *___qtablewidgetitem16 = tableWidget_pecheurs->horizontalHeaderItem(0);
        ___qtablewidgetitem16->setText(QCoreApplication::translate("employees", "ID", nullptr));
        QTableWidgetItem *___qtablewidgetitem17 = tableWidget_pecheurs->horizontalHeaderItem(1);
        ___qtablewidgetitem17->setText(QCoreApplication::translate("employees", "Nom", nullptr));
        QTableWidgetItem *___qtablewidgetitem18 = tableWidget_pecheurs->horizontalHeaderItem(2);
        ___qtablewidgetitem18->setText(QCoreApplication::translate("employees", "Pr\303\251nom", nullptr));
        QTableWidgetItem *___qtablewidgetitem19 = tableWidget_pecheurs->horizontalHeaderItem(3);
        ___qtablewidgetitem19->setText(QCoreApplication::translate("employees", "CIN", nullptr));
        QTableWidgetItem *___qtablewidgetitem20 = tableWidget_pecheurs->horizontalHeaderItem(4);
        ___qtablewidgetitem20->setText(QCoreApplication::translate("employees", "T\303\251l\303\251phone", nullptr));
        QTableWidgetItem *___qtablewidgetitem21 = tableWidget_pecheurs->horizontalHeaderItem(5);
        ___qtablewidgetitem21->setText(QCoreApplication::translate("employees", "N\302\260 Licence", nullptr));
        QTableWidgetItem *___qtablewidgetitem22 = tableWidget_pecheurs->horizontalHeaderItem(6);
        ___qtablewidgetitem22->setText(QCoreApplication::translate("employees", "Date Expiration", nullptr));
        QTableWidgetItem *___qtablewidgetitem23 = tableWidget_pecheurs->horizontalHeaderItem(7);
        ___qtablewidgetitem23->setText(QCoreApplication::translate("employees", "\303\211tat Licence", nullptr));
        QTableWidgetItem *___qtablewidgetitem24 = tableWidget_pecheurs->horizontalHeaderItem(8);
        ___qtablewidgetitem24->setText(QCoreApplication::translate("employees", "Statut", nullptr));
        label_total_count_p->setText(QCoreApplication::translate("employees", "0", nullptr));
        label_total_text_p->setText(QCoreApplication::translate("employees", "TOTAL P\303\212CHEURS", nullptr));
        label_actifs_count_p->setText(QCoreApplication::translate("employees", "0", nullptr));
        label_actifs_text_p->setText(QCoreApplication::translate("employees", "ACTIFS", nullptr));
        label_expire_count_p->setText(QCoreApplication::translate("employees", "0", nullptr));
        label_expire_text_p->setText(QCoreApplication::translate("employees", "EXPIRE BIENT\303\224T", nullptr));
        label_expired_count_p->setText(QCoreApplication::translate("employees", "0", nullptr));
        label_expired_text_p->setText(QCoreApplication::translate("employees", "EXPIR\303\211S", nullptr));
        pushButton_exporter_p->setText(QCoreApplication::translate("employees", "\360\237\223\204 Exporter PDF", nullptr));
        pushButton_statistiques_p->setText(QCoreApplication::translate("employees", "\360\237\223\212 Statistiques", nullptr));
        label_logo_q->setText(QCoreApplication::translate("employees", "\342\232\223", nullptr));
        label_title_q->setText(QCoreApplication::translate("employees", "Port Manager Pro", nullptr));
        label_subtitle_q->setText(QCoreApplication::translate("employees", "SYST\303\210ME DE GESTION MARITIME", nullptr));
#if QT_CONFIG(tooltip)
        pushButton_fullscreen_q->setToolTip(QCoreApplication::translate("employees", "Plein \303\251cran (F11)", nullptr));
#endif // QT_CONFIG(tooltip)
        pushButton_fullscreen_q->setText(QCoreApplication::translate("employees", "\342\233\266", nullptr));
        label_user_info_q->setText(QCoreApplication::translate("employees", "\360\237\221\244 Administrateur", nullptr));
        label_date_info_q->setText(QCoreApplication::translate("employees", "\360\237\223\205 Mardi 05 F\303\251vrier 2026", nullptr));
        pushButton_nav_bateaux_q->setText(QCoreApplication::translate("employees", "\360\237\232\242 Bateaux", nullptr));
        pushButton_nav_pecheurs_q->setText(QCoreApplication::translate("employees", "\360\237\216\243 P\303\252cheurs", nullptr));
        pushButton_nav_factures_q->setText(QCoreApplication::translate("employees", "\360\237\222\260 Factures", nullptr));
        pushButton_nav_captures_q->setText(QCoreApplication::translate("employees", "\360\237\220\237 Captures", nullptr));
        pushButton_nav_employes_q->setText(QCoreApplication::translate("employees", "\360\237\221\245 Employ\303\251s", nullptr));
        pushButton_nav_parkings_q->setText(QCoreApplication::translate("employees", "\360\237\205\277\357\270\217 Parkings", nullptr));
        groupBox_ajout_q->setTitle(QCoreApplication::translate("employees", "\342\236\225 Ajouter un Nouveau Quai", nullptr));
        label_numero->setText(QCoreApplication::translate("employees", "Num\303\251ro", nullptr));
        lineEdit_numero->setPlaceholderText(QCoreApplication::translate("employees", "Ex: Q-01", nullptr));
        label_capacite->setText(QCoreApplication::translate("employees", "Capacit\303\251", nullptr));
        spinBox_capacite->setSuffix(QCoreApplication::translate("employees", " tonnes", nullptr));
        label_zone->setText(QCoreApplication::translate("employees", "Zone", nullptr));
        lineEdit_zone->setPlaceholderText(QCoreApplication::translate("employees", "Ex: Zone Nord", nullptr));
        label_statut->setText(QCoreApplication::translate("employees", "Statut", nullptr));
        comboBox_statut->setItemText(0, QCoreApplication::translate("employees", "Op\303\251rationnel", nullptr));
        comboBox_statut->setItemText(1, QCoreApplication::translate("employees", "Maintenance", nullptr));
        comboBox_statut->setItemText(2, QCoreApplication::translate("employees", "Ferm\303\251", nullptr));

        pushButton_ajouter_q->setText(QCoreApplication::translate("employees", "\342\234\205 Ajouter le Quai", nullptr));
        pushButton_modifier_q->setText(QCoreApplication::translate("employees", "\360\237\222\276 Sauvegarder Modifications", nullptr));
        pushButton_supprimer_q->setText(QCoreApplication::translate("employees", "\360\237\227\221\357\270\217 Supprimer D\303\251finitivement", nullptr));
        pushButton_annuler_q->setText(QCoreApplication::translate("employees", "\342\206\251\357\270\217 Annuler", nullptr));
        lineEdit_recherche_q->setPlaceholderText(QCoreApplication::translate("employees", "\360\237\224\215 Rechercher un quai par zone...", nullptr));
        comboBox_tri_q->setItemText(0, QCoreApplication::translate("employees", "\360\237\223\212 Trier: Nom (A \342\206\222 Z)", nullptr));
        comboBox_tri_q->setItemText(1, QCoreApplication::translate("employees", "\360\237\223\212 Trier: Capacit\303\251 (Croissant)", nullptr));
        comboBox_tri_q->setItemText(2, QCoreApplication::translate("employees", "\360\237\223\212 Trier: Capacit\303\251 (D\303\251croissant)", nullptr));
        comboBox_tri_q->setItemText(3, QCoreApplication::translate("employees", "\360\237\223\212 Trier: Zone", nullptr));

#if QT_CONFIG(tooltip)
        pushButton_rafraichir->setToolTip(QCoreApplication::translate("employees", "Rafra\303\256chir", nullptr));
#endif // QT_CONFIG(tooltip)
        pushButton_rafraichir->setText(QCoreApplication::translate("employees", "\360\237\224\204", nullptr));
        groupBox_liste_q->setTitle(QCoreApplication::translate("employees", "\360\237\223\213 Liste des Quais Enregistr\303\251s", nullptr));
        QTableWidgetItem *___qtablewidgetitem25 = tableWidget_quais->horizontalHeaderItem(0);
        ___qtablewidgetitem25->setText(QCoreApplication::translate("employees", "ID", nullptr));
        QTableWidgetItem *___qtablewidgetitem26 = tableWidget_quais->horizontalHeaderItem(1);
        ___qtablewidgetitem26->setText(QCoreApplication::translate("employees", "Num\303\251ro", nullptr));
        QTableWidgetItem *___qtablewidgetitem27 = tableWidget_quais->horizontalHeaderItem(2);
        ___qtablewidgetitem27->setText(QCoreApplication::translate("employees", "Capacit\303\251 (T)", nullptr));
        QTableWidgetItem *___qtablewidgetitem28 = tableWidget_quais->horizontalHeaderItem(3);
        ___qtablewidgetitem28->setText(QCoreApplication::translate("employees", "Zone", nullptr));
        QTableWidgetItem *___qtablewidgetitem29 = tableWidget_quais->horizontalHeaderItem(4);
        ___qtablewidgetitem29->setText(QCoreApplication::translate("employees", "Statut", nullptr));
        label_stat1_value->setText(QCoreApplication::translate("employees", "0", nullptr));
        label_stat1_label->setText(QCoreApplication::translate("employees", "Total Quais", nullptr));
        label_stat2_value->setText(QCoreApplication::translate("employees", "0", nullptr));
        label_stat2_label->setText(QCoreApplication::translate("employees", "Op\303\251rationnels", nullptr));
        label_stat3_value->setText(QCoreApplication::translate("employees", "0", nullptr));
        label_stat3_label->setText(QCoreApplication::translate("employees", "En Maintenance", nullptr));
        label_stat4_value->setText(QCoreApplication::translate("employees", "0", nullptr));
        label_stat4_label->setText(QCoreApplication::translate("employees", "Capacit\303\251 Totale (T)", nullptr));
        pushButton_export->setText(QCoreApplication::translate("employees", "\360\237\223\244 Exporter Excel", nullptr));
        pushButton_tri_capacite->setText(QCoreApplication::translate("employees", "\342\232\226 Trier par Capacit\303\251", nullptr));
        label_logo_pr->setText(QCoreApplication::translate("employees", "\342\232\223", nullptr));
        label_title_pr->setText(QCoreApplication::translate("employees", "Port Manager Pro", nullptr));
        label_subtitle_pr->setText(QCoreApplication::translate("employees", "SYST\303\210ME DE GESTION MARITIME", nullptr));
#if QT_CONFIG(tooltip)
        pushButton_fullscreen_pr->setToolTip(QCoreApplication::translate("employees", "Plein \303\251cran (F11)", nullptr));
#endif // QT_CONFIG(tooltip)
        pushButton_fullscreen_pr->setText(QCoreApplication::translate("employees", "\342\233\266", nullptr));
        label_user_info_pr->setText(QCoreApplication::translate("employees", "\360\237\221\244 Administrateur", nullptr));
        label_date_info_pr->setText(QCoreApplication::translate("employees", "\360\237\223\205 Mardi 05 F\303\251vrier 2026", nullptr));
        pushButton_nav_bateaux_pr->setText(QCoreApplication::translate("employees", "\360\237\232\242 Bateaux", nullptr));
        pushButton_nav_pecheurs_pr->setText(QCoreApplication::translate("employees", "\360\237\216\243 P\303\252cheurs", nullptr));
        pushButton_nav_factures_pr->setText(QCoreApplication::translate("employees", "\360\237\222\260 Factures", nullptr));
        pushButton_nav_captures_pr->setText(QCoreApplication::translate("employees", "\360\237\220\237 Produits", nullptr));
        pushButton_nav_employes_pr->setText(QCoreApplication::translate("employees", "\360\237\221\245 Employ\303\251s", nullptr));
        pushButton_nav_parkings_pr->setText(QCoreApplication::translate("employees", "\360\237\205\277\357\270\217 Parkings", nullptr));
        groupBox_produit_pr->setTitle(QCoreApplication::translate("employees", "\342\236\225 Ajouter un Nouveau Produit", nullptr));
        label_nom_produit_pr->setText(QCoreApplication::translate("employees", "Nom du Produit", nullptr));
        lineEdit_nom_produit_pr->setPlaceholderText(QCoreApplication::translate("employees", "Ex: Sardine", nullptr));
        label_categorie_pr->setText(QCoreApplication::translate("employees", "Cat\303\251gorie", nullptr));
        comboBox_categorie_pr->setItemText(0, QCoreApplication::translate("employees", "\360\237\220\237 Poissons", nullptr));
        comboBox_categorie_pr->setItemText(1, QCoreApplication::translate("employees", "\360\237\246\236 Crustac\303\251s", nullptr));
        comboBox_categorie_pr->setItemText(2, QCoreApplication::translate("employees", "\360\237\246\221 C\303\251phalopodes", nullptr));
        comboBox_categorie_pr->setItemText(3, QCoreApplication::translate("employees", "\360\237\220\232 Mollusques", nullptr));

        label_prix_unitaire_pr->setText(QCoreApplication::translate("employees", "Prix Unitaire (TND/kg)", nullptr));
        doubleSpinBox_prix_unitaire_pr->setSuffix(QCoreApplication::translate("employees", " TND/kg", nullptr));
        label_stock_pr->setText(QCoreApplication::translate("employees", "Stock Disponible (kg)", nullptr));
        doubleSpinBox_stock_pr->setSuffix(QCoreApplication::translate("employees", " kg", nullptr));
        label_origine_pr->setText(QCoreApplication::translate("employees", "Origine", nullptr));
        lineEdit_origine_pr->setPlaceholderText(QCoreApplication::translate("employees", "Ex: Golfe de Gab\303\250s", nullptr));
        label_statut_pr->setText(QCoreApplication::translate("employees", "Statut", nullptr));
        comboBox_statut_pr->setItemText(0, QCoreApplication::translate("employees", "\342\234\205 Disponible", nullptr));
        comboBox_statut_pr->setItemText(1, QCoreApplication::translate("employees", "\342\217\263 En Attente", nullptr));
        comboBox_statut_pr->setItemText(2, QCoreApplication::translate("employees", "\342\235\214 \303\211puis\303\251", nullptr));

        pushButton_ajouter_pr->setText(QCoreApplication::translate("employees", "\342\234\205 Enregistrer le Produit", nullptr));
        pushButton_modifier_pr->setText(QCoreApplication::translate("employees", "\360\237\222\276 Sauvegarder Modifications", nullptr));
        pushButton_supprimer_pr->setText(QCoreApplication::translate("employees", "\360\237\227\221\357\270\217 Supprimer le Produit", nullptr));
        pushButton_annuler_pr->setText(QCoreApplication::translate("employees", "\342\206\251\357\270\217 Annuler", nullptr));
        lineEdit_recherche_pr->setPlaceholderText(QCoreApplication::translate("employees", "\360\237\224\215 Rechercher un produit (Nom, Cat\303\251gorie, Origine...)", nullptr));
        comboBox_tri_pr->setItemText(0, QCoreApplication::translate("employees", "\360\237\223\212 Trier: Nom (A \342\206\222 Z)", nullptr));
        comboBox_tri_pr->setItemText(1, QCoreApplication::translate("employees", "\360\237\223\212 Trier: Nom (Z \342\206\222 A)", nullptr));
        comboBox_tri_pr->setItemText(2, QCoreApplication::translate("employees", "\360\237\222\260 Trier: Prix \342\206\221", nullptr));
        comboBox_tri_pr->setItemText(3, QCoreApplication::translate("employees", "\360\237\222\260 Trier: Prix \342\206\223", nullptr));
        comboBox_tri_pr->setItemText(4, QCoreApplication::translate("employees", "\360\237\223\246 Trier: Stock \342\206\221", nullptr));
        comboBox_tri_pr->setItemText(5, QCoreApplication::translate("employees", "\360\237\223\246 Trier: Stock \342\206\223", nullptr));

#if QT_CONFIG(tooltip)
        pushButton_reset_filtres_pr->setToolTip(QCoreApplication::translate("employees", "R\303\251initialiser les filtres", nullptr));
#endif // QT_CONFIG(tooltip)
        pushButton_reset_filtres_pr->setText(QCoreApplication::translate("employees", "\360\237\224\204", nullptr));
        groupBox_liste_pr->setTitle(QCoreApplication::translate("employees", "\360\237\223\213 Liste des Produits Enregistr\303\251s", nullptr));
        QTableWidgetItem *___qtablewidgetitem30 = tableWidget_produits_pr->horizontalHeaderItem(0);
        ___qtablewidgetitem30->setText(QCoreApplication::translate("employees", "ID", nullptr));
        QTableWidgetItem *___qtablewidgetitem31 = tableWidget_produits_pr->horizontalHeaderItem(1);
        ___qtablewidgetitem31->setText(QCoreApplication::translate("employees", "Nom du Produit", nullptr));
        QTableWidgetItem *___qtablewidgetitem32 = tableWidget_produits_pr->horizontalHeaderItem(2);
        ___qtablewidgetitem32->setText(QCoreApplication::translate("employees", "Cat\303\251gorie", nullptr));
        QTableWidgetItem *___qtablewidgetitem33 = tableWidget_produits_pr->horizontalHeaderItem(3);
        ___qtablewidgetitem33->setText(QCoreApplication::translate("employees", "Prix Unitaire (TND/kg)", nullptr));
        QTableWidgetItem *___qtablewidgetitem34 = tableWidget_produits_pr->horizontalHeaderItem(4);
        ___qtablewidgetitem34->setText(QCoreApplication::translate("employees", "Stock (kg)", nullptr));
        QTableWidgetItem *___qtablewidgetitem35 = tableWidget_produits_pr->horizontalHeaderItem(5);
        ___qtablewidgetitem35->setText(QCoreApplication::translate("employees", "Origine", nullptr));
        QTableWidgetItem *___qtablewidgetitem36 = tableWidget_produits_pr->horizontalHeaderItem(6);
        ___qtablewidgetitem36->setText(QCoreApplication::translate("employees", "Statut", nullptr));
        label_total_count_pr->setText(QCoreApplication::translate("employees", "0", nullptr));
        label_total_text_pr->setText(QCoreApplication::translate("employees", "TOTAL PRODUITS", nullptr));
        label_disponible_count_pr->setText(QCoreApplication::translate("employees", "0", nullptr));
        label_disponible_text_pr->setText(QCoreApplication::translate("employees", "DISPONIBLES", nullptr));
        label_attente_count_pr->setText(QCoreApplication::translate("employees", "0", nullptr));
        label_attente_text_pr->setText(QCoreApplication::translate("employees", "EN ATTENTE", nullptr));
        label_epuise_count_pr->setText(QCoreApplication::translate("employees", "0", nullptr));
        label_epuise_text_pr->setText(QCoreApplication::translate("employees", "\303\211PUIS\303\211S", nullptr));
        pushButton_exporter_pr->setText(QCoreApplication::translate("employees", "\360\237\223\204 Exporter PDF", nullptr));
        pushButton_statistiques_pr->setText(QCoreApplication::translate("employees", "\360\237\223\212 Statistiques", nullptr));
        pushButton_classement_pr->setText(QCoreApplication::translate("employees", "\360\237\217\206 Classement Rentable", nullptr));
        pushButton_archivage_pr->setText(QCoreApplication::translate("employees", "\360\237\223\246 Archivage Auto", nullptr));
        pushButton_voir_archive_pr->setText(QCoreApplication::translate("employees", "\360\237\223\232 Voir Historique", nullptr));
        pushButton_prediction_ia_pr->setText(QCoreApplication::translate("employees", "\360\237\244\226 Pr\303\251diction IA", nullptr));
#if QT_CONFIG(tooltip)
        pushButton_prediction_ia_pr->setToolTip(QCoreApplication::translate("employees", "Analyser les produits avec l'IA (Groq)", nullptr));
#endif // QT_CONFIG(tooltip)
        label_logo_f->setText(QCoreApplication::translate("employees", "\342\232\223", nullptr));
        label_title_f->setText(QCoreApplication::translate("employees", "Port Manager Pro", nullptr));
        label_subtitle_f->setText(QCoreApplication::translate("employees", "SYST\303\210ME DE GESTION MARITIME", nullptr));
#if QT_CONFIG(tooltip)
        pushButton_fullscreen_f->setToolTip(QCoreApplication::translate("employees", "Plein \303\251cran (F11)", nullptr));
#endif // QT_CONFIG(tooltip)
        pushButton_fullscreen_f->setText(QCoreApplication::translate("employees", "\342\233\266", nullptr));
        label_user_info_f->setText(QCoreApplication::translate("employees", "\360\237\221\244 Administrateur", nullptr));
        label_date_info_f->setText(QCoreApplication::translate("employees", "\360\237\223\205 Mardi 05 F\303\251vrier 2026", nullptr));
        pushButton_nav_bateaux_f->setText(QCoreApplication::translate("employees", "\360\237\232\242 Bateaux", nullptr));
        pushButton_nav_pecheurs_f->setText(QCoreApplication::translate("employees", "\360\237\216\243 P\303\252cheurs", nullptr));
        pushButton_nav_factures_f->setText(QCoreApplication::translate("employees", "\360\237\222\260 Factures", nullptr));
        pushButton_nav_captures_f->setText(QCoreApplication::translate("employees", "\360\237\220\237 Captures", nullptr));
        pushButton_nav_employes_f->setText(QCoreApplication::translate("employees", "\360\237\221\245 Employ\303\251s", nullptr));
        pushButton_nav_parkings_f->setText(QCoreApplication::translate("employees", "\360\237\205\277\357\270\217 Parkings", nullptr));
        groupBox_ajout_f->setTitle(QCoreApplication::translate("employees", "\342\236\225 Ajouter une Transaction", nullptr));
        label_f->setText(QCoreApplication::translate("employees", "Titre", nullptr));
        label_date_add_f->setText(QCoreApplication::translate("employees", "Date", nullptr));
        lineEdit_montant_add_f->setPlaceholderText(QCoreApplication::translate("employees", "Ex: 1500.00", nullptr));
        label_montant_add_f->setText(QCoreApplication::translate("employees", "Montant (TND)", nullptr));
        dateEdit_add_f->setDisplayFormat(QCoreApplication::translate("employees", "dd/MM/yyyy", nullptr));
        label_type_add_f->setText(QCoreApplication::translate("employees", "Type", nullptr));
        comboBox_type_add_f->setItemText(0, QCoreApplication::translate("employees", "\360\237\223\210 Recette", nullptr));
        comboBox_type_add_f->setItemText(1, QCoreApplication::translate("employees", "\360\237\223\211 D\303\251pense", nullptr));

        label_2_f->setText(QCoreApplication::translate("employees", "Sous Type", nullptr));
        comboBox_sous_type_add_f->setItemText(0, QCoreApplication::translate("employees", "Autre", nullptr));
        comboBox_sous_type_add_f->setItemText(1, QCoreApplication::translate("employees", "Salaire", nullptr));
        comboBox_sous_type_add_f->setItemText(2, QCoreApplication::translate("employees", "Frigou", nullptr));
        comboBox_sous_type_add_f->setItemText(3, QCoreApplication::translate("employees", "Quai", nullptr));

        label_3_f->setText(QCoreApplication::translate("employees", "Entit\303\251 Concern\303\251e", nullptr));
        label_statut_add_f->setText(QCoreApplication::translate("employees", "Statut", nullptr));
        comboBox_statut_add_f->setItemText(0, QCoreApplication::translate("employees", "\342\234\205 Achev\303\251e", nullptr));
        comboBox_statut_add_f->setItemText(1, QCoreApplication::translate("employees", "\342\217\263 En attente", nullptr));
        comboBox_statut_add_f->setItemText(2, QCoreApplication::translate("employees", "\342\235\214 Annul\303\251e", nullptr));

        label_description_add_f->setText(QCoreApplication::translate("employees", "Description", nullptr));
        lineEdit_description_add_f->setPlaceholderText(QCoreApplication::translate("employees", "Description de la transaction", nullptr));
        pushButton_ajouter_f->setText(QCoreApplication::translate("employees", "\342\234\205 Enregistrer", nullptr));
        pushButton_renouveler_f->setText(QCoreApplication::translate("employees", "\360\237\224\204 Renouveler", nullptr));
        pushButton_supprimer_f->setText(QCoreApplication::translate("employees", "\360\237\227\221\357\270\217 Supprimer", nullptr));
        pushButton_modifier_f->setText(QCoreApplication::translate("employees", "\342\206\251\357\270\217 Annuler", nullptr));
        lineEdit_recherche_f->setPlaceholderText(QCoreApplication::translate("employees", "\360\237\224\215 Rechercher une transaction...", nullptr));
        comboBox_tri_f->setItemText(0, QCoreApplication::translate("employees", "\360\237\223\212 Trier: Date \342\206\223", nullptr));
        comboBox_tri_f->setItemText(1, QCoreApplication::translate("employees", "\360\237\223\212 Trier: Date \342\206\221", nullptr));
        comboBox_tri_f->setItemText(2, QCoreApplication::translate("employees", "\360\237\222\260 Trier: Montant \342\206\221", nullptr));
        comboBox_tri_f->setItemText(3, QCoreApplication::translate("employees", "\360\237\222\260 Trier: Montant \342\206\223", nullptr));

#if QT_CONFIG(tooltip)
        pushButton_reset_filtres_f->setToolTip(QCoreApplication::translate("employees", "R\303\251initialiser les filtres", nullptr));
#endif // QT_CONFIG(tooltip)
        pushButton_reset_filtres_f->setText(QCoreApplication::translate("employees", "\360\237\224\204", nullptr));
        groupBox_liste_f->setTitle(QCoreApplication::translate("employees", "\360\237\223\213 Historique des Transactions", nullptr));
        QTableWidgetItem *___qtablewidgetitem37 = tableWidget_transactions_f->horizontalHeaderItem(0);
        ___qtablewidgetitem37->setText(QCoreApplication::translate("employees", "ID", nullptr));
        QTableWidgetItem *___qtablewidgetitem38 = tableWidget_transactions_f->horizontalHeaderItem(1);
        ___qtablewidgetitem38->setText(QCoreApplication::translate("employees", "Titre", nullptr));
        QTableWidgetItem *___qtablewidgetitem39 = tableWidget_transactions_f->horizontalHeaderItem(2);
        ___qtablewidgetitem39->setText(QCoreApplication::translate("employees", "Date", nullptr));
        QTableWidgetItem *___qtablewidgetitem40 = tableWidget_transactions_f->horizontalHeaderItem(3);
        ___qtablewidgetitem40->setText(QCoreApplication::translate("employees", "Montant", nullptr));
        QTableWidgetItem *___qtablewidgetitem41 = tableWidget_transactions_f->horizontalHeaderItem(4);
        ___qtablewidgetitem41->setText(QCoreApplication::translate("employees", "Type", nullptr));
        QTableWidgetItem *___qtablewidgetitem42 = tableWidget_transactions_f->horizontalHeaderItem(5);
        ___qtablewidgetitem42->setText(QCoreApplication::translate("employees", "Sous Type", nullptr));
        QTableWidgetItem *___qtablewidgetitem43 = tableWidget_transactions_f->horizontalHeaderItem(6);
        ___qtablewidgetitem43->setText(QCoreApplication::translate("employees", "Statut", nullptr));
        QTableWidgetItem *___qtablewidgetitem44 = tableWidget_transactions_f->horizontalHeaderItem(7);
        ___qtablewidgetitem44->setText(QCoreApplication::translate("employees", "Description", nullptr));
        QTableWidgetItem *___qtablewidgetitem45 = tableWidget_transactions_f->horizontalHeaderItem(8);
        ___qtablewidgetitem45->setText(QCoreApplication::translate("employees", "Entit\303\251", nullptr));
        label_total_count_f->setText(QCoreApplication::translate("employees", "0", nullptr));
        label_total_text_f->setText(QCoreApplication::translate("employees", "TOTAL", nullptr));
        label_recettes_value_f->setText(QCoreApplication::translate("employees", "0 TND", nullptr));
        label_recettes_text_f->setText(QCoreApplication::translate("employees", "RECETTES", nullptr));
        label_depenses_value_f->setText(QCoreApplication::translate("employees", "0 TND", nullptr));
        label_depenses_text_f->setText(QCoreApplication::translate("employees", "D\303\211PENSES", nullptr));
        label_balance_value_f->setText(QCoreApplication::translate("employees", "0 TND", nullptr));
        label_balance_text_f->setText(QCoreApplication::translate("employees", "SOLDE", nullptr));
        pushButton_archiver_f->setText(QCoreApplication::translate("employees", "Archiver", nullptr));
        pushButton_exporter_pdf_f->setText(QCoreApplication::translate("employees", "\360\237\223\212 Exporter Excel", nullptr));
        pushButton_statistiques_f->setText(QCoreApplication::translate("employees", "\360\237\223\212 Statistiques", nullptr));
    } // retranslateUi

};

namespace Ui {
    class employees: public Ui_employees {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_EMPLOYEES_H

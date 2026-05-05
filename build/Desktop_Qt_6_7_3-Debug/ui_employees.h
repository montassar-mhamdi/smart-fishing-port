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
#include <QtWidgets/QDoubleSpinBox>
#include <QtWidgets/QFrame>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QStackedWidget>
#include <QtWidgets/QTableWidget>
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
    QSpacerItem *horizontalSpacer_right_login;
    QSpacerItem *verticalSpacer_bottom_login;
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
        frame_login_card->setMinimumSize(QSize(450, 550));
        frame_login_card->setMaximumSize(QSize(450, 550));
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


        horizontalLayout_login->addWidget(frame_login_card);

        horizontalSpacer_right_login = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        horizontalLayout_login->addItem(horizontalSpacer_right_login);


        verticalLayout_2->addLayout(horizontalLayout_login);

        verticalSpacer_bottom_login = new QSpacerItem(20, 40, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);

        verticalLayout_2->addItem(verticalSpacer_bottom_login);


        verticalLayout_login->addWidget(frame_login);

        stackedWidget->addWidget(page_login);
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

        verticalLayout->addWidget(stackedWidget);

        employees->setCentralWidget(centralwidget);

        retranslateUi(employees);

        stackedWidget->setCurrentIndex(2);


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
        label_recovery_title->setText(QCoreApplication::translate("employees", "R\303\251cup\303\251ration du Mot de Passe", nullptr));
        label_recovery_subtitle->setText(QCoreApplication::translate("employees", "R\303\251pondez aux questions de s\303\251curit\303\251", nullptr));
        label_cin_recovery->setText(QCoreApplication::translate("employees", "Num\303\251ro CIN", nullptr));
        lineEdit_cin_recovery->setPlaceholderText(QCoreApplication::translate("employees", "Entrez votre num\303\251ro CIN", nullptr));
        label_question1->setText(QCoreApplication::translate("employees", "Question 1: Quel est le nom de votre premier animal ?", nullptr));
        lineEdit_reponse1->setPlaceholderText(QCoreApplication::translate("employees", "Votre r\303\251ponse", nullptr));
        label_question2->setText(QCoreApplication::translate("employees", "Question 2: Quel est le nom de jeune fille de votre m\303\250re ?", nullptr));
        lineEdit_reponse2->setPlaceholderText(QCoreApplication::translate("employees", "Votre r\303\251ponse", nullptr));
        label_question3->setText(QCoreApplication::translate("employees", "Question 3: Dans quelle ville \303\252tes-vous n\303\251(e) ?", nullptr));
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
    } // retranslateUi

};

namespace Ui {
    class employees: public Ui_employees {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_EMPLOYEES_H

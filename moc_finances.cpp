/****************************************************************************
** Meta object code from reading C++ file 'finances.h'
**
** Created by: The Qt Meta Object Compiler version 68 (Qt 6.4.2)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include <memory>
#include "finances.h"
#include <QtGui/qtextcursor.h>
#include <QtCore/qmetatype.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'finances.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 68
#error "This file was generated using the moc from 6.4.2. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

#ifndef Q_CONSTINIT
#define Q_CONSTINIT
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
namespace {
struct qt_meta_stringdata_finances_t {
    uint offsetsAndSizes[22];
    char stringdata0[9];
    char stringdata1[24];
    char stringdata2[1];
    char stringdata3[21];
    char stringdata4[19];
    char stringdata5[17];
    char stringdata6[18];
    char stringdata7[9];
    char stringdata8[23];
    char stringdata9[22];
    char stringdata10[18];
};
#define QT_MOC_LITERAL(ofs, len) \
    uint(sizeof(qt_meta_stringdata_finances_t::offsetsAndSizes) + ofs), len 
Q_CONSTINIT static const qt_meta_stringdata_finances_t qt_meta_stringdata_finances = {
    {
        QT_MOC_LITERAL(0, 8),  // "finances"
        QT_MOC_LITERAL(9, 23),  // "onTableSelectionChanged"
        QT_MOC_LITERAL(33, 0),  // ""
        QT_MOC_LITERAL(34, 20),  // "onEnregistrerClicked"
        QT_MOC_LITERAL(55, 18),  // "onSupprimerClicked"
        QT_MOC_LITERAL(74, 16),  // "onAnnulerClicked"
        QT_MOC_LITERAL(91, 17),  // "onSousTypeChanged"
        QT_MOC_LITERAL(109, 8),  // "sousType"
        QT_MOC_LITERAL(118, 22),  // "onExporterExcelClicked"
        QT_MOC_LITERAL(141, 21),  // "onStatistiquesClicked"
        QT_MOC_LITERAL(163, 17)   // "onArchiverClicked"
    },
    "finances",
    "onTableSelectionChanged",
    "",
    "onEnregistrerClicked",
    "onSupprimerClicked",
    "onAnnulerClicked",
    "onSousTypeChanged",
    "sousType",
    "onExporterExcelClicked",
    "onStatistiquesClicked",
    "onArchiverClicked"
};
#undef QT_MOC_LITERAL
} // unnamed namespace

Q_CONSTINIT static const uint qt_meta_data_finances[] = {

 // content:
      10,       // revision
       0,       // classname
       0,    0, // classinfo
       8,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       0,       // signalCount

 // slots: name, argc, parameters, tag, flags, initial metatype offsets
       1,    0,   62,    2, 0x08,    1 /* Private */,
       3,    0,   63,    2, 0x08,    2 /* Private */,
       4,    0,   64,    2, 0x08,    3 /* Private */,
       5,    0,   65,    2, 0x08,    4 /* Private */,
       6,    1,   66,    2, 0x08,    5 /* Private */,
       8,    0,   69,    2, 0x08,    7 /* Private */,
       9,    0,   70,    2, 0x08,    8 /* Private */,
      10,    0,   71,    2, 0x08,    9 /* Private */,

 // slots: parameters
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, QMetaType::QString,    7,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,

       0        // eod
};

Q_CONSTINIT const QMetaObject finances::staticMetaObject = { {
    QMetaObject::SuperData::link<QWidget::staticMetaObject>(),
    qt_meta_stringdata_finances.offsetsAndSizes,
    qt_meta_data_finances,
    qt_static_metacall,
    nullptr,
    qt_incomplete_metaTypeArray<qt_meta_stringdata_finances_t,
        // Q_OBJECT / Q_GADGET
        QtPrivate::TypeAndForceComplete<finances, std::true_type>,
        // method 'onTableSelectionChanged'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onEnregistrerClicked'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onSupprimerClicked'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onAnnulerClicked'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onSousTypeChanged'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        // method 'onExporterExcelClicked'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onStatistiquesClicked'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onArchiverClicked'
        QtPrivate::TypeAndForceComplete<void, std::false_type>
    >,
    nullptr
} };

void finances::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<finances *>(_o);
        (void)_t;
        switch (_id) {
        case 0: _t->onTableSelectionChanged(); break;
        case 1: _t->onEnregistrerClicked(); break;
        case 2: _t->onSupprimerClicked(); break;
        case 3: _t->onAnnulerClicked(); break;
        case 4: _t->onSousTypeChanged((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1]))); break;
        case 5: _t->onExporterExcelClicked(); break;
        case 6: _t->onStatistiquesClicked(); break;
        case 7: _t->onArchiverClicked(); break;
        default: ;
        }
    }
}

const QMetaObject *finances::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *finances::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_finances.stringdata0))
        return static_cast<void*>(this);
    return QWidget::qt_metacast(_clname);
}

int finances::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QWidget::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 8)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 8;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 8)
            *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType();
        _id -= 8;
    }
    return _id;
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE

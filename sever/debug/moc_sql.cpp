/****************************************************************************
** Meta object code from reading C++ file 'sql.h'
**
** Created by: The Qt Meta Object Compiler version 67 (Qt 5.12.10)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../sql.h"
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'sql.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 67
#error "This file was generated using the moc from 5.12.10. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
struct qt_meta_stringdata_SQL_t {
    QByteArrayData data[15];
    char stringdata0[261];
};
#define QT_MOC_LITERAL(idx, ofs, len) \
    Q_STATIC_BYTE_ARRAY_DATA_HEADER_INITIALIZER_WITH_OFFSET(len, \
    qptrdiff(offsetof(qt_meta_stringdata_SQL_t, stringdata0) + ofs \
        - idx * sizeof(QByteArrayData)) \
    )
static const qt_meta_stringdata_SQL_t qt_meta_stringdata_SQL = {
    {
QT_MOC_LITERAL(0, 0, 3), // "SQL"
QT_MOC_LITERAL(1, 4, 21), // "on_pushButton_clicked"
QT_MOC_LITERAL(2, 26, 0), // ""
QT_MOC_LITERAL(3, 27, 12), // "Show_Weather"
QT_MOC_LITERAL(4, 40, 14), // "QNetworkReply*"
QT_MOC_LITERAL(5, 55, 5), // "reply"
QT_MOC_LITERAL(6, 61, 23), // "on_older_manege_clicked"
QT_MOC_LITERAL(7, 85, 22), // "on_menu_manege_clicked"
QT_MOC_LITERAL(8, 108, 19), // "on_Add_kind_clicked"
QT_MOC_LITERAL(9, 128, 22), // "on_delete_kind_clicked"
QT_MOC_LITERAL(10, 151, 20), // "on_find_kind_clicked"
QT_MOC_LITERAL(11, 172, 21), // "on_older_find_clicked"
QT_MOC_LITERAL(12, 194, 21), // "on_older_list_clicked"
QT_MOC_LITERAL(13, 216, 23), // "on_unship_older_clicked"
QT_MOC_LITERAL(14, 240, 20) // "on_show_kind_clicked"

    },
    "SQL\0on_pushButton_clicked\0\0Show_Weather\0"
    "QNetworkReply*\0reply\0on_older_manege_clicked\0"
    "on_menu_manege_clicked\0on_Add_kind_clicked\0"
    "on_delete_kind_clicked\0on_find_kind_clicked\0"
    "on_older_find_clicked\0on_older_list_clicked\0"
    "on_unship_older_clicked\0on_show_kind_clicked"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_SQL[] = {

 // content:
       8,       // revision
       0,       // classname
       0,    0, // classinfo
      11,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       0,       // signalCount

 // slots: name, argc, parameters, tag, flags
       1,    0,   69,    2, 0x08 /* Private */,
       3,    1,   70,    2, 0x08 /* Private */,
       6,    0,   73,    2, 0x08 /* Private */,
       7,    0,   74,    2, 0x08 /* Private */,
       8,    0,   75,    2, 0x08 /* Private */,
       9,    0,   76,    2, 0x08 /* Private */,
      10,    0,   77,    2, 0x08 /* Private */,
      11,    0,   78,    2, 0x08 /* Private */,
      12,    0,   79,    2, 0x08 /* Private */,
      13,    0,   80,    2, 0x08 /* Private */,
      14,    0,   81,    2, 0x08 /* Private */,

 // slots: parameters
    QMetaType::Void,
    QMetaType::Void, 0x80000000 | 4,    5,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,

       0        // eod
};

void SQL::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<SQL *>(_o);
        Q_UNUSED(_t)
        switch (_id) {
        case 0: _t->on_pushButton_clicked(); break;
        case 1: _t->Show_Weather((*reinterpret_cast< QNetworkReply*(*)>(_a[1]))); break;
        case 2: _t->on_older_manege_clicked(); break;
        case 3: _t->on_menu_manege_clicked(); break;
        case 4: _t->on_Add_kind_clicked(); break;
        case 5: _t->on_delete_kind_clicked(); break;
        case 6: _t->on_find_kind_clicked(); break;
        case 7: _t->on_older_find_clicked(); break;
        case 8: _t->on_older_list_clicked(); break;
        case 9: _t->on_unship_older_clicked(); break;
        case 10: _t->on_show_kind_clicked(); break;
        default: ;
        }
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        switch (_id) {
        default: *reinterpret_cast<int*>(_a[0]) = -1; break;
        case 1:
            switch (*reinterpret_cast<int*>(_a[1])) {
            default: *reinterpret_cast<int*>(_a[0]) = -1; break;
            case 0:
                *reinterpret_cast<int*>(_a[0]) = qRegisterMetaType< QNetworkReply* >(); break;
            }
            break;
        }
    }
}

QT_INIT_METAOBJECT const QMetaObject SQL::staticMetaObject = { {
    &QMainWindow::staticMetaObject,
    qt_meta_stringdata_SQL.data,
    qt_meta_data_SQL,
    qt_static_metacall,
    nullptr,
    nullptr
} };


const QMetaObject *SQL::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *SQL::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_SQL.stringdata0))
        return static_cast<void*>(this);
    return QMainWindow::qt_metacast(_clname);
}

int SQL::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QMainWindow::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 11)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 11;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 11)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 11;
    }
    return _id;
}
struct qt_meta_stringdata_QThread_Task_t {
    QByteArrayData data[5];
    char stringdata0[52];
};
#define QT_MOC_LITERAL(idx, ofs, len) \
    Q_STATIC_BYTE_ARRAY_DATA_HEADER_INITIALIZER_WITH_OFFSET(len, \
    qptrdiff(offsetof(qt_meta_stringdata_QThread_Task_t, stringdata0) + ofs \
        - idx * sizeof(QByteArrayData)) \
    )
static const qt_meta_stringdata_QThread_Task_t qt_meta_stringdata_QThread_Task = {
    {
QT_MOC_LITERAL(0, 0, 12), // "QThread_Task"
QT_MOC_LITERAL(1, 13, 20), // "requestWeatherSignal"
QT_MOC_LITERAL(2, 34, 0), // ""
QT_MOC_LITERAL(3, 35, 4), // "task"
QT_MOC_LITERAL(4, 40, 11) // "weatherTask"

    },
    "QThread_Task\0requestWeatherSignal\0\0"
    "task\0weatherTask"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_QThread_Task[] = {

 // content:
       8,       // revision
       0,       // classname
       0,    0, // classinfo
       3,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       1,       // signalCount

 // signals: name, argc, parameters, tag, flags
       1,    0,   29,    2, 0x06 /* Public */,

 // slots: name, argc, parameters, tag, flags
       3,    0,   30,    2, 0x0a /* Public */,
       4,    0,   31,    2, 0x0a /* Public */,

 // signals: parameters
    QMetaType::Void,

 // slots: parameters
    QMetaType::Void,
    QMetaType::Void,

       0        // eod
};

void QThread_Task::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<QThread_Task *>(_o);
        Q_UNUSED(_t)
        switch (_id) {
        case 0: _t->requestWeatherSignal(); break;
        case 1: _t->task(); break;
        case 2: _t->weatherTask(); break;
        default: ;
        }
    } else if (_c == QMetaObject::IndexOfMethod) {
        int *result = reinterpret_cast<int *>(_a[0]);
        {
            using _t = void (QThread_Task::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&QThread_Task::requestWeatherSignal)) {
                *result = 0;
                return;
            }
        }
    }
    Q_UNUSED(_a);
}

QT_INIT_METAOBJECT const QMetaObject QThread_Task::staticMetaObject = { {
    &QObject::staticMetaObject,
    qt_meta_stringdata_QThread_Task.data,
    qt_meta_data_QThread_Task,
    qt_static_metacall,
    nullptr,
    nullptr
} };


const QMetaObject *QThread_Task::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *QThread_Task::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_QThread_Task.stringdata0))
        return static_cast<void*>(this);
    return QObject::qt_metacast(_clname);
}

int QThread_Task::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QObject::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 3)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 3;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 3)
            *reinterpret_cast<int*>(_a[0]) = -1;
        _id -= 3;
    }
    return _id;
}

// SIGNAL 0
void QThread_Task::requestWeatherSignal()
{
    QMetaObject::activate(this, &staticMetaObject, 0, nullptr);
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE

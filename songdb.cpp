#include "songdb.h"
#include <QCoreApplication>
#include <QDir>
#include <QDebug>

//单例模式
Songdb &Songdb::only_instance()
{
    static Songdb s;
    return s;
}
//打开并建表
bool Songdb::init(const QString &dbPath)
{
    m_lastError.clear();

    if(m_db.isOpen())
        return true;

    const QString path = dbPath.isEmpty()?QCoreApplication::applicationDirPath()+"/songs.db":dbPath;

    m_db = QSqlDatabase::addDatabase("QSQLITE");
    m_db.setDatabaseName(path);

    if(!m_db.open())
    {
        setError("database error:"+m_db.lastError().text()+"path:"+path);
        return false;
    }

    qDebug()<<"database open:"<<path;
    return createTable();
}

void Songdb::close()
{
    if(m_db.isOpen())
        m_db.close();
}

bool Songdb::addSong(const QString &name)
{
    m_lastError.clear();

    if(name.isEmpty())
        return false;

    if(!m_db.isOpen())
    {
        setError("database is close");
        return false;
    }

    QSqlQuery q(m_db);
    q.prepare("INSERT OR IGNORE INTO Songs(name,is_fav) VALUES(?,0)");
    q.addBindValue(name);

    if(!q.exec())
    {
        setError("insert error"+name+" "+q.lastError().text());
        return false;
    }
    return true;
}

bool Songdb::updateSong(const QString &name, bool fav)
{
    m_lastError.clear();
    if(name.isEmpty())
        return false;

    if(!m_db.isOpen())
    {
        setError("database is close");
        return false;
    }

    QSqlQuery q(m_db);
    q.prepare("UPDATE Songs SET is_fav=? WHERE name=?");
    q.addBindValue(fav?1:0);
    q.addBindValue(name);

    if(!q.exec())
    {
        setError("update error"+q.lastError().text());
        return false;
    }

    return q.numRowsAffected()>0;
}

bool Songdb::isFavorite(const QString &name)
{
    m_lastError.clear();
    if(!m_db.isOpen())
    {
        return false;
    }

    QSqlQuery q(m_db);
    q.prepare("SELECT is_fav FROM Songs WHERE name =?");
    q.addBindValue(name);

    if(q.exec() && q.next())
        return q.value(0).toInt() != 0;

    return false;
}

QStringList Songdb::favSongs()
{
    QStringList list;
    m_lastError.clear();
    if(!m_db.isOpen())
        return list;

    QSqlQuery q(m_db);
    if(!q.exec("SELECT name FROM Songs WHERE is_fav=1 ORDER BY name"))
    {

        setError("select fav error:"+q.lastError().text());
        return list;
    }

    while(q.next())
    {
        list.append(q.value(0).toString());
    }
    return list;
}

QVector<SongInfo> Songdb::allSongs()
{
    QVector<SongInfo> list;
    m_lastError.clear();
    if(!m_db.isOpen())
        return list;

    QSqlQuery q(m_db);
    if(!q.exec("SELECT name,is_fav FROM Songs ORDER BY name"))
    {
        setError("select all error:"+q.lastError().text());
        return list;
    }

    while(q.next())
    {
        SongInfo s;
        s.name = q.value(0).toString();
        s.isFav = q.value(1).toInt() != 0;
        list.append(s);
    }
    return list;
}

bool Songdb::createTable()
{
    QSqlQuery query(m_db);
    const QString sql = "CREATE TABLE IF NOT EXISTS Songs("
                        "name TEXT PRIMARY KEY NOT NULL,"
                        "is_fav INTEGER NOT NULL DEFAULT 0)";

    if(!query.exec(sql))
    {
        setError("table create error"+query.lastError().text());
        return false;
    }

    qDebug()<<"table create success";
    return true;
}

void Songdb::setError(const QString &text)
{
    m_lastError = text;
    qDebug()<<"database:"<<text;
}





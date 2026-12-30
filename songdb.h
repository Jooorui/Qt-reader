#ifndef SONGDB_H
#define SONGDB_H

#include <QString>
#include <QStringList>
#include <QVector>
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>

struct SongInfo
{
    QString name;
    bool isFav = false;
};

class Songdb
{
public:

    static Songdb &only_instance();

    Songdb(const Songdb &) = delete ;
    Songdb &operator=(const Songdb &) = delete ;

    //打开数据库加初始化
    bool init(const QString &dbPath = QString());
    void close();

    bool isOpen() const
    {
        return m_db.isOpen();
    }
    QString lastError() const{return m_lastError;}
    //增
    bool addSong(const QString &name);
    //改
    bool updateSong(const QString &name,bool fav);
    //删
    bool delSong(const QString &name);
    //查
    bool isFavorite(const QString &name);
    QStringList favSongs(); //所有收藏歌曲
    QVector<SongInfo> allSongs();    //全部记录
private:
    Songdb(){}
    ~Songdb(){}

    bool createTable();
    void setError(const QString &text);
    QSqlDatabase m_db;
    QString m_lastError;

};




#endif // SONGDB_H

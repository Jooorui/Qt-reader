#ifndef WIDGET_H
#define WIDGET_H

#include <QWidget>
#include <QVector>
#include <QThread>
#include <QMutex>
#include <QPropertyAnimation>
#include <QScrollBar>
#include <QDateTime>
#include <QAbstractButton>
#include <QTimer>
#include <songdb.h>
#include <QListWidgetItem>

namespace Ui {
class Widget;
}

struct Song{
    QString s_name;
    QString s_lyrics;
};

struct Lyrics{
    double time;
    QString word;
};

class Widget : public QWidget
{
    Q_OBJECT

public:
    explicit Widget(QWidget *parent = nullptr);
    ~Widget();
    //统一发送命令,方便后续复用
    void sendCmd(QString msg);
    //扫描文件夹里的歌曲并装进容器
    void scanSongs();
    //初始化mplayer
    void mplayer_init();
    //转换时间格式
    QString timeTypeExchange(int time);

    //扫描当前歌曲的歌词
    void scanLyrics();
    //用time_now决定显示哪几行歌词
    void refreshLyrics();

    //歌词列表
    //初始化外表样式
    void initLyricsList();
    //讲ly灌进list_lyrics控件
    void buildLyricsList();
    //设置行字体样式
    void setLyricsStyle(int idx,bool cur);
    //平滑滚动到某一行(歌词移动)
    void moveLyrics(int idx);

    //解决漏音延迟
    void beginVolumeFix();
    //填充歌名列表
    void refreshSongList();
    void addSongItem(const QString &name,int songIndex);    //加一行
    void playSongAt(int songIndex); //播放点击的音乐
    void updateSongListHighlight(); //当前播放音乐为高亮
    void syncFavButton(bool fav);        //同步"收藏"外观（box_fav + 爱心）
    QString displayName(const QString &name);   //去后缀
    int indexOfSong(const QString &name);   //用歌名找下标
    //封面窗口尺寸设置
    void resizeEvent(QResizeEvent *e) override;

signals:
    //改变音量的信号
    void soundHasChange(int index);
    //切歌
    void songHasChange();


private slots:
    //开始、暂停按钮
    void on_btn_on_off_clicked();
    //下一首
    void on_btn_next_clicked();
    //上一首
    void on_btn_last_clicked();
    //音量按钮
    void on_btn_sound_clicked();
    //音量改变槽函数
    void soundChange(int index);
    //当前音乐时间
    void onTimePos(double sec);
    //当前音乐总时长
    void onTimeAll(double all);
    //时间进度条拖到
    void timeBarPressed();
    void timeBarMoved(int pos);
    void timeBarRelease();
    //快进与倒退
    void on_btn_backtime_clicked();
    void on_btn_skip_clicked();
    //收藏键
    void on_box_fav_stateChanged(int arg1);
    //歌名列表全部键
    void on_btn_all_clicked();
    //歌名列表收藏键
    void on_btn_fav_clicked();

    void on_list_song_itemClicked(QListWidgetItem *item);

private:
    Ui::Widget *ui;
    //储存当前歌曲和歌词
    QVector<Song> songs;
    QVector<Lyrics> ly;

    //有名管道描述符
    int fi;
    //无名管道
    int pi[2];

    //按钮判断符
    bool first_on_off_btn = true;
    bool btn_y_n = true;

    bool first_sound_btn = true;
    bool btn_sound_y_n = true;

    //歌曲序号（上一首，下一首）
    int pos_song = 0;
    //歌曲的总数
    int count_song = 0;
    //歌名
    QString song_now_name="";
    //当前音量
    int sound_now = 50;

    //线程指针
    QThread *m_thread = nullptr;
    QMutex m_fifoMutex;

    //当前时长和总时长
    int time_now = 0;
    int time_all = 0;

    //判断是否处于暂停
    bool on_pause = false;

    //判断是否在拖动时间进度条,和拖动后的时间
    bool moveTimeBar = false;
    int toTime = 0;

    //暂停期间改变的位置
    int m_pendingseek = -1;
    //seek抑制窗口
    int m_seekTarget = -1;
    qint64 m_seekUnitl = 0;     //抑制截止时间
    //当前歌词位置
    int ly_pos = -1;

    //歌词上下留几行空白行
    int block_line = 0;
    //固定歌词行高
    int lyrics_high = 40;
    //滚动画面
    QPropertyAnimation *m_scrollAnim = nullptr;

    //收藏爱心按钮（替代原来的 box_fav 显示）
    QAbstractButton *m_heart = nullptr;


    //解决漏音延迟
    QTimer *soundFixTimer = nullptr;
    int soundFixCount = 0;

    //自动跳转下一首触发域
    double time_over = 0;
    //区别歌名列表
    int song_list_sort = 0;
    //拖到时间时歌曲播完判断
    bool m_dragAborted = false;
    //封面设置
    QHash<QString,QPixmap> m_coverCache;
    QPixmap findCover(const QString &songName);
    void updateCover();

    //是否在收藏歌单中操作 收藏歌曲 收藏中歌的位置
    bool isFavList = false;
    bool isFavFin = false;
    QStringList songs_fav;
    int pos_songFav = 0;

};

#endif // WIDGET_H

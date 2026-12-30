#include "widget.h"
#include "ui_widget.h"
#include <QPainter>
#include <QPen>
#include <QRadialGradient>
#include <QLinearGradient>
#include <QIcon>
#include <QAbstractButton>


namespace {

// 心形按钮：可勾选，勾上填充玫红，未勾只有描边
class HeartButton : public QAbstractButton
{
public:
    explicit HeartButton(QWidget *parent = nullptr) : QAbstractButton(parent)
    {
        setCheckable(true);
        setCursor(Qt::PointingHandCursor);
    }

protected:
    void paintEvent(QPaintEvent *) override
    {
        QPainter p(this);
        p.setRenderHint(QPainter::Antialiasing, true);

        const QRectF r = QRectF(rect()).adjusted(3, 2, -3, -2);

        // 心形路径（归一化坐标）
        QPainterPath path;
        auto X = [&](qreal v){ return r.left() + r.width()  * v; };
        auto Y = [&](qreal v){ return r.top()  + r.height() * v; };

        path.moveTo(X(0.50), Y(0.92));
        path.cubicTo(X(0.06), Y(0.60), X(0.06), Y(0.26), X(0.28), Y(0.18));
        path.cubicTo(X(0.42), Y(0.13), X(0.50), Y(0.26), X(0.50), Y(0.33));
        path.cubicTo(X(0.50), Y(0.26), X(0.58), Y(0.13), X(0.72), Y(0.18));
        path.cubicTo(X(0.94), Y(0.26), X(0.94), Y(0.60), X(0.50), Y(0.92));

        if(isChecked())
        {
            p.setPen(QPen(QColor("#ff4d6d"), 2));
            p.setBrush(QColor("#ff4d6d"));
        }
        else
        {
            p.setPen(QPen(QColor("#9aa4b2"), 2));
            p.setBrush(Qt::NoBrush);
        }
        p.drawPath(path);
    }
};

// 箭头图标（上一首/下一首）：圆角折线，比实心三角更精致
// 上一首 / 下一首：实心三角 + 竖条（经典播放器"跳曲"图标）
QIcon makeSkipIcon(bool toPrev, int size = 34, const QColor &color = QColor("#3c454d"))
{
    QPixmap pm(size, size);
    pm.fill(Qt::transparent);

    QPainter p(&pm);
    p.setRenderHint(QPainter::Antialiasing, true);
    p.setPen(Qt::NoPen);
    p.setBrush(color);

    const qreal w = size, h = size;

    QPainterPath tri;
    if(toPrev)
    {
        tri.moveTo(w * 0.74, h * 0.18);          //三角朝左
        tri.lineTo(w * 0.36, h * 0.50);
        tri.lineTo(w * 0.74, h * 0.82);
        tri.closeSubpath();
        p.drawPath(tri);
        p.drawRoundedRect(QRectF(w * 0.22, h * 0.18, w * 0.10, h * 0.64),
                          w * 0.05, w * 0.05);   //竖条在左
    }
    else
    {
        tri.moveTo(w * 0.26, h * 0.18);          //三角朝右
        tri.lineTo(w * 0.64, h * 0.50);
        tri.lineTo(w * 0.26, h * 0.82);
        tri.closeSubpath();
        p.drawPath(tri);
        p.drawRoundedRect(QRectF(w * 0.68, h * 0.18, w * 0.10, h * 0.64),
                          w * 0.05, w * 0.05);   //竖条在右
    }

    return QIcon(pm);
}

// 播放 / 暂停：播放是实心三角，暂停是两根圆角竖条
// 快退 / 快进：两个三角（经典 rewind / forward 图标）
QIcon makeSeekIcon(bool backward, int size = 30, const QColor &color = QColor("#3c454d"))
{
    QPixmap pm(size, size);
    pm.fill(Qt::transparent);

    QPainter p(&pm);
    p.setRenderHint(QPainter::Antialiasing, true);
    p.setPen(Qt::NoPen);
    p.setBrush(color);

    const qreal w = size, h = size;

    // dir = -1 朝左, +1 朝右
    auto tri = [&](qreal x0, qreal dir)
    {
        QPainterPath t;
        t.moveTo(x0, h * 0.20);
        t.lineTo(x0 + dir * w * 0.30, h * 0.50);
        t.lineTo(x0, h * 0.80);
        t.closeSubpath();
        p.drawPath(t);
    };

    if(backward)
    {
        tri(w * 0.78, -1);      //后面那个三角
        tri(w * 0.50, -1);      //前面那个三角
    }
    else
    {
        tri(w * 0.22, +1);
        tri(w * 0.50, +1);
    }

    return QIcon(pm);
}

QIcon makePlayPauseIcon(bool playing, int size = 26, const QColor &color = QColor("#ffffff"))
{
    QPixmap pm(size, size);
    pm.fill(Qt::transparent);

    QPainter p(&pm);
    p.setRenderHint(QPainter::Antialiasing, true);
    p.setPen(Qt::NoPen);
    p.setBrush(color);

    const qreal w = size, h = size;

    if(playing)
    {
        p.drawRoundedRect(QRectF(w * 0.32, h * 0.24, w * 0.12, h * 0.52), w * 0.06, w * 0.06);
        p.drawRoundedRect(QRectF(w * 0.56, h * 0.24, w * 0.12, h * 0.52), w * 0.06, w * 0.06);
    }
    else
    {
        QPainterPath tri;
        tri.moveTo(w * 0.38, h * 0.22);          //稍微右移，视觉更居中
        tri.lineTo(w * 0.76, h * 0.50);
        tri.lineTo(w * 0.38, h * 0.78);
        tri.closeSubpath();
        p.drawPath(tri);
    }

    return QIcon(pm);
}

// 统一设置"播放/暂停"按钮（和上一首/下一首同一套扁平图标风格）
void applyPlayButton(QPushButton *btn, bool playing, int btnSize = 60, int iconSize = 38)
{
    btn->setText(QString());
    btn->setIconSize(QSize(iconSize, iconSize));
    btn->setIcon(makePlayPauseIcon(playing, iconSize, QColor("#3c454d")));
    btn->setToolTip(playing ? "暂停" : "播放");
    btn->setFixedSize(btnSize, btnSize);
    btn->setStyleSheet(
        "QPushButton{border:none;background:transparent;padding:0px;font-size:1px;}"
        "QPushButton:pressed{background:#dfe6ee;border-radius:32px;}"
        "QPushButton:disabled{background:transparent;}");
}

} // namespace
#include <QDebug>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>
#include <dirent.h>
#include <fcntl.h>
#include <string.h>
#include <QPixmap>
#include <QFile>
#include <QRegularExpression>
#include <algorithm>
#include <QTextCodec>
#include <cstdlib>
#include <ctime>
#include <QPainter>
#include <QPainterPath>
#include <QResizeEvent>

Widget::Widget(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::Widget)
{
    ui->setupUi(this);
    initLyricsList();

    ui->time_bar->setStyleSheet(R"QSS(
QSlider { background: transparent; outline: none; }
QSlider::groove:horizontal {
    height: 18px;
    background: #e3e8ef;
    border-radius: 9px;
}
QSlider::sub-page:horizontal {      /* 手柄左边：已播放部分 */
    background: #2f6fed;
    border-radius: 9px;
}
QSlider::add-page:horizontal {      /* 手柄右边：未播放部分 */
    background: #e3e8ef;
    border-radius: 9px;
}
QSlider::handle:horizontal {
    width: 44px;
    margin: -14px 0;                /* 手柄上下溢出滑槽，手指更好按 */
    border-radius: 22px;
    background: #2f6fed;
}
QSlider::handle:horizontal:pressed {
    background: #1e5fd9;
}
)QSS");

    ui->sound_bar->setStyleSheet(R"QSS(
QSlider { background: transparent; outline: none; }
QSlider::groove:vertical {
    width: 18px;
    background: #e3e8ef;
    border-radius: 9px;
}
QSlider::sub-page:vertical {        /* 手柄上方：剩余，灰色（垂直滑块 sub-page 在上方） */
    background: #e3e8ef;
    border-radius: 9px;
}
QSlider::add-page:vertical {        /* 手柄下方（最小值→当前值）：已用音量，蓝色 */
    background: #2f6fed;
    border-radius: 9px;
}
QSlider::handle:vertical {
    height: 44px;
    margin: 0 -14px;                /* 手柄左右溢出滑槽 */
    border-radius: 22px;
    background: #2f6fed;
}
QSlider::handle:vertical:pressed {
    background: #1e5fd9;
}
)QSS");
    ui->list_song->setStyleSheet(
        "QListWidget{ background: rgba(255,255,255,0.85);"
        "             border-radius: 12px; border: none; }"
        "QListWidget::item{ padding: 8px 12px; }");
    ui->list_lyrics->show();
    ui->list_song->show();

    const QColor  arrowColor("#3c454d");      //深灰，浅底上清晰
    const QString flatBtn = "QPushButton{border:none;background:transparent;}"
                            "QPushButton:pressed{background:#e8eef5;border-radius:22px;}";

    ui->btn_last->setText(QString());
    ui->btn_next->setText(QString());
    ui->btn_last->setIcon(makeSkipIcon(true, 36, arrowColor));
    ui->btn_next->setIcon(makeSkipIcon(false, 36, arrowColor));
    ui->btn_last->setIconSize(QSize(36, 36));
    ui->btn_next->setIconSize(QSize(36, 36));
    ui->btn_last->setStyleSheet(flatBtn);
    ui->btn_next->setStyleSheet(flatBtn);
    ui->btn_last->setToolTip("上一首");
    ui->btn_next->setToolTip("下一首");

    // 退10秒 / 跳10秒：双三角图标（无边框）
    ui->btn_backtime->setText(QString());
    ui->btn_skip->setText(QString());
    ui->btn_backtime->setIcon(makeSeekIcon(true, 32, arrowColor));
    ui->btn_skip->setIcon(makeSeekIcon(false, 32, arrowColor));
    ui->btn_backtime->setIconSize(QSize(32, 32));
    ui->btn_skip->setIconSize(QSize(32, 32));
    ui->btn_backtime->setStyleSheet(flatBtn);
    ui->btn_skip->setStyleSheet(flatBtn);
    ui->btn_backtime->setToolTip("后退 10 秒");
    ui->btn_skip->setToolTip("前进 10 秒");

    // 播放/暂停按钮：黑色圆角方块 + 白色图标（初始为"播放"三角）
    applyPlayButton(ui->btn_on_off, false);

    qApp->setStyleSheet("QWidget#Widget{background:#f6f8fa;}");

    // 「全部 / 收藏」：白底胶囊按钮
    const QString chipBtn =
        "QPushButton{background:#ffffff;border:1px solid #d9e0e7;border-radius:16px;"
        "color:#3c454d;font-size:10pt;padding:8px 10px;}"
        "QPushButton:pressed{background:#e6edf5;}";
    ui->btn_all->setStyleSheet(chipBtn);
    ui->btn_fav->setStyleSheet(chipBtn);

    // 播放模式：去掉圆点的分段控件，选中项高亮
    const QString seg =
        "QRadioButton{spacing:0;padding:5px 10px;border-radius:12px;"
        "color:#5b6670;font-size:10pt;}"
        "QRadioButton::indicator{width:0;height:0;}"
        "QRadioButton:checked{background:#e8f0ff;color:#2f6fed;font-weight:bold;}";
    ui->rbtn_order->setStyleSheet(seg);
    ui->rbtn_random->setStyleSheet(seg);
    ui->rbtn_loop->setStyleSheet(seg);
    ui->group_order->setStyleSheet(
        "QGroupBox{border:none;margin:0;padding:0;}"
        "QGroupBox::title{height:0;}");

    // 时间文字：灰色
    ui->lab_time_now->setStyleSheet("color:#7a8794;font-size:10pt;");
    ui->lab_time_all->setStyleSheet("color:#7a8794;font-size:10pt;");

    m_heart = new HeartButton(this);
    {
        const QRect cb   = ui->box_fav->geometry();
        const int   side = 38;                    //正方形，心形不变形
        m_heart->setGeometry(cb.left(), cb.center().y() - side / 2, side, side);
    }
    m_heart->setToolTip("收藏");
    ui->box_fav->hide();

    // 点爱心 → 同步给 box_fav（触发 stateChanged → 写库 + 刷新列表）
    connect(m_heart, &QAbstractButton::toggled, this, [this](bool on){
        ui->box_fav->setChecked(on);
    });

    // 程序改 box_fav（切歌）→ 同步爱心外观
    connect(ui->box_fav, &QCheckBox::toggled, this, [this](bool on){
        if(!m_heart) return;
        QSignalBlocker b(m_heart);
        m_heart->setChecked(on);
    });
    //初始化
    ui->lab_song_name->setAlignment(Qt::AlignCenter);
    QFont f =ui->lab_song_name->font();
    f.setPixelSize(20);
    ui->lab_song_name->setFont(f);

    ui->widget_2->setStyleSheet("QWidget#widget_2 { background-color:#f2f2f2;}");
    ui->sound_bar->setRange(0,100);
    ui->sound_bar->setValue(50);
    ui->rbtn_order->setChecked(true);
    Songdb::only_instance().init();
    sound_now = 50;
    soundFixTimer = new QTimer(this);
    soundFixTimer->setInterval(5);
    srand(time(NULL));
    //初始化mplayer
    mplayer_init();
    //扫描歌曲
    scanSongs();
    refreshSongList();
    updateCover();
    //线程读当前歌曲进度
    m_thread = QThread::create([this]{
        int tick = 0;
        while(!QThread::currentThread()->isInterruptionRequested())
        {
            //每100ms请求一次
            if(tick % 5 == 0 && on_pause == false)
            {
                QMutexLocker locker(&m_fifoMutex);
                this->sendCmd("get_time_pos\n");
            }
            if(tick % 50 == 0 && on_pause == false)
            {
                QMutexLocker locker(&m_fifoMutex);
                this->sendCmd("get_time_length\n");
            }
            tick++;
            //非堵塞读
            char tmp[512];
            ssize_t n;
            while((n = read(pi[0],tmp,sizeof(tmp)-1)) > 0)
            {
                tmp[n] = '\0';
                const QList<QByteArray> lines = QByteArray(tmp, int(n)).split('\n');
                for(const QByteArray &one : lines)
                {
                    const QString msg = QString::fromUtf8(one).trimmed();
                    if(msg.startsWith("ANS_TIME_POSITION="))
                    {
                        const double sec = msg.mid(18).toDouble();
                        if(sec >= 0)
                            QMetaObject::invokeMethod(this,"onTimePos",
                                                      Qt::QueuedConnection, Q_ARG(double,sec));
                    }
                    else if(msg.startsWith("ANS_LENGTH="))
                    {
                        const double len = msg.mid(11).toDouble();
                        if(len > 0)
                            QMetaObject::invokeMethod(this,"onTimeAll",
                                                      Qt::QueuedConnection, Q_ARG(double,len));
                    }

                }

            }
            QThread::msleep(20);
        }
    });
    //连接信号和槽
    connect(this,&Widget::soundHasChange,this,&Widget::soundChange);
    connect(ui->sound_bar,&QSlider::valueChanged,this,&Widget::soundChange);
    //切歌重置
    connect(this,&Widget::songHasChange,this,[=](){
        sendCmd(QString("volume %1 1\n").arg(sound_now));
        ui->sound_bar->setValue(sound_now);
        ui->time_bar->setValue(0);
        ui->lab_time_now->setText("00:00");
        ui->lab_time_all->setText("00:00");

        if(!songs.isEmpty())
        {
            const bool fav = Songdb::only_instance().isFavorite(songs.at(pos_song).s_name);
            syncFavButton(fav);            //★ 同时更新 box_fav 和爱心
        }

        time_all = 0;
        time_now = 0;
        scanLyrics();
        buildLyricsList();
        updateSongListHighlight();
        updateCover();

    });
    connect(ui->time_bar,&QSlider::sliderPressed,this,&Widget::timeBarPressed);
    connect(ui->time_bar,&QSlider::sliderMoved,this,&Widget::timeBarMoved);
    connect(ui->time_bar,&QSlider::sliderReleased,this,&Widget::timeBarRelease);
    connect(soundFixTimer,&QTimer::timeout,this,[this]{
        sendCmd(QString("volume %1 1\n").arg(sound_now));
        if(sound_now == 0)
            sendCmd("mute 1\n");
        if(++soundFixCount >=10)
        {
            sendCmd("pause\n");
            soundFixTimer->stop();
            ui->btn_on_off->setEnabled(true);
        }
    });
    //启动线程
    m_thread->start();
}

Widget::~Widget()
{
    if(m_thread)
    {
        m_thread->requestInterruption();
        m_thread->wait(1500);
        delete  m_thread;
    }
    delete ui;
}
//实现统一发送命名
void Widget::sendCmd(QString msg)
{
    QByteArray m = msg.toUtf8();
    write(fi,m.data(),size_t(m.size()));
    return;
}
//扫描文件夹里的所有歌曲，并添加进容器
void Widget::scanSongs()
{
    //打开文件夹
    DIR *dir = opendir("/mnt/song");
    if(dir == NULL)
    {
        qDebug()<<"目录路径错误"<<endl;
        return;
    }

    struct dirent *fp = NULL;
    while((fp = readdir(dir)))
    {
        if(fp->d_type == DT_REG)
        {
            QString filename = fp->d_name;
            if(filename.endsWith(".mp3",Qt::CaseInsensitive))
            {
                struct Song s;
                QString songLyrics = filename;
                songLyrics.replace(".mp3",".lrc");
                s.s_name = filename;
                s.s_lyrics = songLyrics;
                songs.push_back(s);
                Songdb::only_instance().addSong(s.s_name);
                count_song = songs.size();
            }
        }
    }
    return;

}

void Widget::mplayer_init()
{
    //创建有名管道
    unlink("fifo_cmf");
    if(mkfifo("fifo_cmd",0666)<0)
        perror("mkfifo");
    //创建无名管道
    pipe(pi);

    //创建子进程
    int pid = fork();




    if(pid == 0)
    {
        //修改开发板返回数据的路径
        dup2(pi[1],1);

        execlp("mplayer","mplayer","-ac","mad","-idle","-slave","-quiet","-input","file=./fifo_cmd",NULL);

    }
    else {
        //打开有名管道
        fi = open("fifo_cmd",O_RDWR);
        //让无名管道非堵塞读
        fcntl(pi[0],F_SETFL,fcntl(pi[0],F_GETFL) | O_NONBLOCK);
        if(fi < 0)
        {
            qDebug()<<"fi = "<<fi<<endl;
            exit(-1);
        }
        qDebug()<<"fi = "<<fi<<endl;
        ::close(pi[1]);
    }
}

QString Widget::timeTypeExchange(int time)
{

        return QString("%1:%2").arg(time/60,2,10,QChar('0')).arg(time%60,2,10,QChar('0'));

}

void Widget::scanLyrics()
{
    ly.clear();
    ly_pos = -1;
    ui->list_lyrics->clear();
    if(songs.isEmpty() || pos_song <0 || pos_song >= songs.size())
        return;
    //获取当前歌词文件名
    const QString path = QString("/mnt/song/%1").arg(songs.at(pos_song).s_lyrics);
    //打开文件
    QFile f(path);
    if(!f.open(QIODevice::ReadOnly | QIODevice::Text))
    {
        qDebug()<<"歌词文件打不开:"<<path;
        return ;
    }

    const QByteArray raw = f.readAll();
    f.close();
    QString text = QString::fromUtf8(raw);
    if(text.contains(QChar::ReplacementCharacter))
    {
        QTextCodec *codec = QTextCodec::codecForName("GBK");
        if(codec)
            text = codec->toUnicode(raw);

    }

    //匹配规则只匹配已时间开头的歌词部分
    static const QRegularExpression timeRe(QStringLiteral("^\\[(\\d{1,3}):(\\d{1,2}).(\\d{1,3})\\]"));

    const QStringList lines = text.split('\n');
    for(QString line : lines)
    {
        line = line.trimmed();
        if(line.isEmpty())
            continue;

        const QRegularExpressionMatch m = timeRe.match(line);
        if(!m.hasMatch())
            continue;

        const int mm = m.captured(1).toInt();
        const int ss = m.captured(2).toInt();

        const QString fracStr = m.captured(3);
        double frac = fracStr.toDouble();
        if(fracStr.size() == 3) frac /= 1000.0;
        else if(fracStr.size() == 2) frac /= 100.0;
        else if(fracStr.size() == 1) frac /= 10.0;

        Lyrics l;
        l.time = mm * 60 + ss + frac;
        l.word = line.mid(m.capturedLength()).trimmed();

        if(l.word.isEmpty())
            continue;                       // 纯时间戳（间奏）跳过

        ly.push_back(l);
    }

    std::sort(ly.begin(),ly.end(),[](const Lyrics &a,const Lyrics &b){
        return a.time<b.time;
    });

}

void Widget::refreshLyrics()
{
    if(ly.isEmpty())
        return;
    //找到当前歌词位置
    int idx = -1;
    for(int i=0;i<ly.size();++i)
    {
        if(ly.at(i).time<=time_now)
        {
            idx = i;
        }
        else {
            break;
        }
    }
    //没到第一句
    const int cur = (idx < 0) ? 0 : idx;

    if(cur == ly_pos)
        return;

    //恢复上一行歌词样式
    setLyricsStyle(ly_pos,false);
    setLyricsStyle(cur,true);
    ly_pos = cur;

    moveLyrics(cur);
}

void Widget::initLyricsList()
{
    //纯展示，不能点击编辑
    ui->list_lyrics->setSelectionMode(QAbstractItemView::NoSelection);
    ui->list_lyrics->setEditTriggers(QAbstractItemView::NoEditTriggers);
    ui->list_lyrics->setFocusPolicy(Qt::NoFocus);
    ui->list_lyrics->setAttribute(Qt::WA_TransparentForMouseEvents,true);
    //隐藏滚动条，去边框
    ui->list_lyrics->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    ui->list_lyrics->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    ui->list_lyrics->setFrameShape(QFrame::NoFrame);
    ui->list_lyrics->setStyleSheet(
                "QListWidget { background: transparent; border: none;}"
                "QListWidget::item { padding: 0px;}");
    //逐像素滚动，固定行高
    ui->list_lyrics->setVerticalScrollMode(QAbstractItemView::ScrollPerPixel);
    ui->list_lyrics->setUniformItemSizes(true);
    ui->list_lyrics->setSpacing(0);

}
//设置列表加数据
void Widget::buildLyricsList()
{
    ui->list_lyrics->clear();
    ly_pos = -1;

    if(ly.isEmpty())
        return;

    //留白行数
    const int viewH = ui->list_lyrics->height();
    block_line = viewH/(2*lyrics_high) + 1;

    auto makeItem = [&](const QString &text)
    {
        auto *it = new QListWidgetItem(text);
        it->setSizeHint(QSize(0,lyrics_high));
        it->setTextAlignment(Qt::AlignCenter);
        it->setForeground(QColor("#9aa4b2"));
        QFont f = it->font();
        f.setPixelSize(14);
        it->setFont(f);
        ui->list_lyrics->addItem(it);
    };

    for(int i = 0; i<block_line ;++i)
        makeItem(QString());

    for(const Lyrics &l : ly)
    {
        makeItem(l.word);
    }

    for(int i=0;i<block_line;++i)
        makeItem(QString());
    ui->list_lyrics->verticalScrollBar()->setValue(0);

}
//当前歌词加粗变大
void Widget::setLyricsStyle(int idx, bool cur)
{
    if(idx < 0 || idx >= ly.size())
        return;

    QListWidgetItem *it = ui->list_lyrics->item(idx + block_line);
    if(!it)
        return;

    QFont f = it->font();
    f.setBold(cur);
    f.setPointSize(cur ? 20 : 14);
    it->setFont(f);
    it->setForeground(cur ? QColor("#16223a") : QColor("#9aa4b2"));
}

void Widget::moveLyrics(int idx)
{
    QScrollBar *bar = ui->list_lyrics->verticalScrollBar();
    const int viewH = ui->list_lyrics->viewport()->height();

    const int rowCenter = (idx + block_line) * lyrics_high + lyrics_high/2;
    int target = rowCenter - viewH/2;
    target = qBound(bar->minimum(),target,bar->maximum());

    if(!m_scrollAnim)
    {
        m_scrollAnim = new QPropertyAnimation(bar,"value",this);
        m_scrollAnim->setDuration(280);
        m_scrollAnim->setEasingCurve(QEasingCurve::OutCubic);
    }

    m_scrollAnim->stop();
    m_scrollAnim->setStartValue(bar->value());
    m_scrollAnim->setEndValue(target);
    m_scrollAnim->start();
}

void Widget::beginVolumeFix()
{
    sendCmd(QString("volume %1 1\n").arg(sound_now));
    soundFixCount = 0;
    soundFixTimer->start();
}

void Widget::refreshSongList()
{
    ui->list_song->clear();
    if(song_list_sort == 1)
    {
        for(int i=0;i<songs.size();i++)
            addSongItem(songs.at(i).s_name,i);
        ui->list_song->show();

    }
    else if(song_list_sort == 2)
    {
        const QStringList favs = Songdb::only_instance().favSongs();
        songs_fav = favs;
        int i =0;
        for(const QString &name : favs)
        {
            const int idx = indexOfSong(name);
            if(idx >= 0)
            {
                addSongItem(name,idx);
            }
            //
            if(songs.at(pos_song).s_name == name)
                pos_songFav = i;
            i++;
            //
        }
        if(ui->list_song->count() == 0)
        {
            QListWidgetItem *it = new QListWidgetItem(QString("暂无收藏歌曲"),ui->list_song);
            it->setData(Qt::UserRole,-1);
            it->setFlags(it->flags() & ~Qt::ItemIsSelectable);
        }
    }
    else if(song_list_sort == 0)
    {
        ui->list_song->clear();
        ui->list_song->setVisible(false);
        return;
    }
    ui->lab_song_name->setText(displayName(songs.at(pos_song).s_name));
    updateSongListHighlight();
    ui->list_song->setVisible(true);
}

void Widget::addSongItem(const QString &name, int songIndex)
{
    QListWidgetItem *it = new QListWidgetItem(displayName(name),ui->list_song);
    it->setData(Qt::UserRole,songIndex);
    it->setSizeHint(QSize(0,40));
}

void Widget::playSongAt(int songIndex)
{
    if(ui->time_bar->isSliderDown()||moveTimeBar)
    {
        m_dragAborted = true;
        moveTimeBar = false;
        toTime = 0;
        m_pendingseek = -1;
    }

    if(songIndex<0 || songIndex>=songs.size())
        return;
    pos_song = songIndex;

    const int pf = songs_fav.indexOf(songs.at(pos_song).s_name);
    if(pf>=0)
        pos_songFav = pf;


    QString msg = QString("loadfile \"/mnt/song/%1\"\n").arg(songs.at(pos_song).s_name);
    sendCmd(msg);
    sendCmd("pause\n");
    beginVolumeFix();

    //暂停开始按钮
    first_on_off_btn = false;
    btn_y_n = false;
    applyPlayButton(ui->btn_on_off, true);   //正在播放 → 显示暂停图标
    //音量按钮
    first_sound_btn = false;
    btn_sound_y_n = false;
    //重置总时长
    emit songHasChange();

    on_pause = false;
    updateSongListHighlight();

}

void Widget::updateSongListHighlight()
{
    ui->lab_song_name->setText(displayName(songs.at(pos_song).s_name));
    for(int r = 0;r<ui->list_song->count();++r)
    {
        QListWidgetItem *it = ui->list_song->item(r);
        const bool cur = (it->data(Qt::UserRole).toInt()==pos_song);

        QFont f = it->font();
        f.setBold(cur);
        it->setFont(f);

        it->setForeground(cur? QBrush(QColor("#2f6fed")):QBrush(QColor("#333333")));
        if(cur)
            ui->list_song->scrollToItem(it,QAbstractItemView::PositionAtCenter);
    }
}

void Widget::syncFavButton(bool fav)
{
    {
        QSignalBlocker b(ui->box_fav);        //不触发 stateChanged（避免重复写库）
        ui->box_fav->setChecked(fav);
    }

    if(m_heart)
    {
        QSignalBlocker b(m_heart);            //不触发 toggled（避免回环）
        m_heart->setChecked(fav);
    }
}

QString Widget::displayName(const QString &name)
{
    QString s = name;
    const int dot = s.lastIndexOf('.');
    if(dot>0)
        s = s.left(dot);
    s+=".lrc";

    const QString path = QString("/mnt/song/%1").arg(s);
    //打开文件
    QFile f(path);
    if(!f.open(QIODevice::ReadOnly | QIODevice::Text))
    {
        qDebug()<<"歌词文件打不开:"<<path;
        return nullptr;
    }

    const QByteArray raw = f.readAll();
    f.close();
    QString text = QString::fromUtf8(raw);
    if(text.contains(QChar::ReplacementCharacter))
    {
        QTextCodec *codec = QTextCodec::codecForName("GBK");
        if(codec)
            text = codec->toUnicode(raw);
    }
    //匹配规则只匹配已时间开头的歌词部分
    static const QRegularExpression timeRe(QStringLiteral("^\\[(\\d{1,3}):(\\d{1,2}).(\\d{1,3})\\]"));

    const QStringList lines = text.split('\n');
    for(QString line : lines)
    {
        line = line.trimmed();
        if(line.isEmpty())
            continue;

        const QRegularExpressionMatch m = timeRe.match(line);
        if(!m.hasMatch())
            continue;

        QString name = line.mid(m.capturedLength()).trimmed();

        return name;                      // 返回第一句歌词（歌名）
    }
    return nullptr;
}

int Widget::indexOfSong(const QString &name)
{
    for(int i = 0;i < songs.size();i++)
    {
        if(songs.at(i).s_name == name)
            return i;
    }
    return -1;
}

void Widget::resizeEvent(QResizeEvent *e)
{
    QWidget::resizeEvent(e);
    updateCover();
}




void Widget::on_btn_on_off_clicked()
{
    if(first_on_off_btn)
    {
        QString msg = QString("loadfile \"/mnt/song/%1\"\n").arg(songs[pos_song].s_name);
        sendCmd(msg);
        beginVolumeFix();
        applyPlayButton(ui->btn_on_off, true);   //正在播放 → 显示暂停图标
        first_on_off_btn = false;
        btn_y_n = false;
        //重置总时长
        emit songHasChange();

        return;
    }

    QString msg = QString("pause\n");
    sendCmd(msg);

    if(on_pause && m_pendingseek >= 0 )
    {
        sendCmd(QString("seek %1 2\n").arg(m_pendingseek));
        m_pendingseek = -1;
    }

    if(btn_y_n == false){
        applyPlayButton(ui->btn_on_off, false);  //已暂停 → 显示播放三角
        btn_y_n = true;
        on_pause = true;
    }
    else {
        applyPlayButton(ui->btn_on_off, true);   //正在播放 → 显示暂停图标
        btn_y_n = false;
        on_pause = false;
    }



}

void Widget::on_btn_next_clicked()
{
    if(ui->time_bar->isSliderDown()||moveTimeBar)
    {
        m_dragAborted = true;
        moveTimeBar = false;
        toTime = 0;
        m_pendingseek = -1;
    }

    if(isFavFin)
        {
            if(songs_fav.isEmpty())
            {
                return;
            }

            if(ui->rbtn_order->isChecked())
                pos_songFav = (pos_songFav + 1) % songs_fav.size();
            else if(ui->rbtn_loop->isChecked());
            else if(ui->rbtn_random->isChecked())
                pos_songFav = rand() % songs_fav.size();


            const int idx = indexOfSong(songs_fav.at(pos_songFav));
            if(idx < 0)
            {
                return;
            }
            pos_song = idx;

            sendCmd(QString("loadfile \"/mnt/song/%1\"\n").arg(songs_fav.at(pos_songFav)));
            sendCmd("pause\n");
        }
        else
        {
            if(songs.isEmpty())
                return;

            if(ui->rbtn_order->isChecked())
                pos_song = (pos_song + 1) % songs.size();
            else if(ui->rbtn_loop->isChecked())
                ;
            else if(ui->rbtn_random->isChecked())
                pos_song = rand() % songs.size();

            sendCmd(QString("loadfile \"/mnt/song/%1\"\n").arg(songs.at(pos_song).s_name));
            sendCmd("pause\n");
        }

    beginVolumeFix();
    //重置按钮
    //暂停开始按钮
    first_on_off_btn = false;
    btn_y_n = false;
    applyPlayButton(ui->btn_on_off, true);   //正在播放 → 显示暂停图标
    //音量按钮
    first_sound_btn = false;
    btn_sound_y_n = false;
    //重置总时长
    emit songHasChange();

    on_pause = false;


}

void Widget::on_btn_last_clicked()
{
    if(ui->time_bar->isSliderDown()||moveTimeBar)
    {
        m_dragAborted = true;
        moveTimeBar = false;
        toTime = 0;
        m_pendingseek = -1;
    }
    if(isFavFin)
    {
        if(songs_fav.isEmpty()) return;

        if(ui->rbtn_order->isChecked())
            pos_songFav = (pos_songFav - 1 + songs_fav.size()) % songs_fav.size();
        else if(ui->rbtn_random->isChecked())
            pos_songFav = rand() % songs_fav.size();

        const int idx = indexOfSong(songs_fav.at(pos_songFav));
        if(idx < 0) return;
        pos_song = idx;

        sendCmd(QString("loadfile \"/mnt/song/%1\"\n").arg(songs_fav.at(pos_songFav)));
        sendCmd("pause\n");
    }
    else
    {
        if(songs.isEmpty()) return;

        if(ui->rbtn_order->isChecked())
            pos_song = (pos_song - 1 + songs.size()) % songs.size();
        else if(ui->rbtn_random->isChecked())
            pos_song = rand() % songs.size();

        sendCmd(QString("loadfile \"/mnt/song/%1\"\n").arg(songs.at(pos_song).s_name));
        sendCmd("pause\n");
    }

    beginVolumeFix();

    first_on_off_btn = false;
    btn_y_n = false;
    applyPlayButton(ui->btn_on_off, true);   //正在播放 → 显示暂停图标

    //重置总时长
    emit songHasChange();

    on_pause = false;

    return;
}

void Widget::on_btn_sound_clicked()
{
    if(first_sound_btn)
    {
        first_sound_btn = false;
        ui->sound_bar->setValue(0);
        sound_now = 0;

    }
    else
    {
        if(sound_now == 0)
        {
            sound_now = 40;
            ui->sound_bar->setValue(40);
            ui->btn_sound->setIcon(QIcon(":/image/sound_on.JPG"));

        }
        else {
            sound_now = 0;
            ui->sound_bar->setValue(0);
            ui->btn_sound->setIcon(QIcon(":/image/sound_off.png"));
        }
    }
}
//改变音量
void Widget::soundChange(int index)
{
    QString msg = QString("pausing_keep_force volume %1 1\n").arg(index);
    sendCmd(msg);
    if(index > 50 && sound_now <=50)
    {
        ui->btn_sound->setIcon(QIcon(":/image/sound_loud.JPG"));
    }
    else if(index <= 50 && index > 0 && (sound_now > 50 || sound_now == 0))
    {
        ui->btn_sound->setIcon(QIcon(":/image/sound_on.JPG"));
    }
    else if(index == 0)
    {
        ui->btn_sound->setIcon(QIcon(":/image/sound_off.png"));
    }
    sound_now = index;
}

void Widget::onTimePos(double sec)
{

    if(on_pause)
        return;

    time_over = sec;

    if(time_all > 0&&(time_all -time_over<=0.5))
    {
        ui->btn_next->click();
        return;
    }

    if(ui->time_bar->isSliderDown())
        return;

    if(m_seekTarget >= 0 )
    {
        const qint64 nowMs = QDateTime::currentMSecsSinceEpoch();
        if(qAbs(int(sec) - m_seekTarget) <= 2 || nowMs > m_seekUnitl)
            m_seekTarget = -1;
        else {
            return;
        }
    }


    if(moveTimeBar && !ui->time_bar->isSliderDown())
        moveTimeBar = false; 

    time_now = int(sec);
    ui->lab_time_now->setText(timeTypeExchange(time_now));
    if(time_all>0)
        ui->time_bar->setValue(time_now);
    refreshLyrics();



}

void Widget::onTimeAll(double all)
{
    time_all = int(all);
    ui->time_bar->setRange(0,time_all);
    ui->lab_time_all->setText(timeTypeExchange(time_all));

}

void Widget::timeBarPressed()
{

    moveTimeBar = true;
}

void Widget::timeBarMoved(int pos)
{

    toTime = pos;
    if(on_pause)
        m_pendingseek = pos;
    ui->lab_time_now->setText(timeTypeExchange(pos));
    refreshLyrics();

}

void Widget::timeBarRelease()
{

    moveTimeBar = false;

    if(m_dragAborted)
    {
        m_dragAborted = false;
        ui->time_bar->setValue(0);
        ui->lab_time_now->setText("00:00");
        return;
    }

    if(time_all <= 0)
    {
        ui->time_bar->setValue(0);
        ui->lab_time_now->setText("00:00");
        return;
    }

    if(time_all > 0 && toTime >=time_all -1)
    {
        ui->btn_next->click();
        return;
    }

    const int upper = (time_all > 2) ? time_all-2:(time_all>0?time_all:toTime);

    time_now = qBound(0,toTime,time_all > 0 ? time_all : upper);

    sendCmd(QString("pausing_keep_force seek %1 2\n").arg(time_now));

    if(on_pause)
        m_pendingseek = time_now;

    m_seekTarget = time_now;
    m_seekUnitl = QDateTime::currentMSecsSinceEpoch() + 1000;

    ui->lab_time_now->setText(timeTypeExchange(time_now));
    if(time_all>0)
        ui->time_bar->setValue(time_now);
    refreshLyrics();
}

void Widget::on_btn_backtime_clicked()
{
    if(first_on_off_btn)
    {
        QString msg = QString("loadfile \"/mnt/song/%1\"\n").arg(songs[pos_song].s_name);
        sendCmd(msg);
        beginVolumeFix();
        applyPlayButton(ui->btn_on_off, true);   //正在播放 → 显示暂停图标
        first_on_off_btn = false;
        btn_y_n = false;
        //重置总时长
        emit songHasChange();
    }

    if(time_now <=10)
    {
        sendCmd("pausing_keep_force seek 0 2\n");
        time_now = 0;
        ui->time_bar->setValue(0);
        ui->lab_time_now->setText("00:00");
    }
    else {
        time_now -= 10;
        sendCmd(QString("pausing_keep_force seek %1 2\n").arg(time_now));
        ui->time_bar->setValue(time_now);
        ui->lab_time_now->setText(timeTypeExchange(time_now));
    }

    if(on_pause)
        m_pendingseek = time_now;

    refreshLyrics();

}

void Widget::on_btn_skip_clicked()
{
    if(first_on_off_btn)
    {
        QString msg = QString("loadfile \"/mnt/song/%1\"\n").arg(songs[pos_song].s_name);
        sendCmd(msg);
        beginVolumeFix();
        applyPlayButton(ui->btn_on_off, true);   //正在播放 → 显示暂停图标
        first_on_off_btn = false;
        btn_y_n = false;
        //重置总时长
        emit songHasChange();
    }


    if(((time_all - time_now)<=10) && time_all > 0)
    {
        ui->btn_next->click();
    }
    else {
        time_now += 10;
        sendCmd(QString("pausing_keep_force seek %1 2\n").arg(time_now));
        ui->time_bar->setValue(time_now);
        ui->lab_time_now->setText(timeTypeExchange(time_now));
    }

    if(on_pause)
        m_pendingseek = time_now;

    refreshLyrics();
}



void Widget::on_box_fav_stateChanged(int arg1)
{
    bool fav = false;
    if(arg1>0)
        fav = true;
    else {
        fav = false;
    }
    Songdb::only_instance().updateSong(songs[pos_song].s_name,fav);
    refreshSongList();
}

void Widget::on_btn_all_clicked()
{
    isFavList = false;
    if(song_list_sort == 1){
        ui->list_song->setVisible(false);
        song_list_sort = 0;
        return;
    }
    song_list_sort = 1;
    refreshSongList();
}

void Widget::on_btn_fav_clicked()
{
    isFavList = true;
    if(song_list_sort == 2)
    {
        ui->list_song->setVisible(false);
        song_list_sort =  0;
        return;
    }
    song_list_sort = 2;
    refreshSongList();
}

void Widget::on_list_song_itemClicked(QListWidgetItem *item)
{
    if(!item)
        return;
    const int idx = item->data(Qt::UserRole).toInt();
    if(idx<0)
        return;
    playSongAt(idx);
    if(isFavList)
    {
        isFavFin = true;
    }
    else {
        isFavFin = false;
    }
}

QPixmap Widget::findCover(const QString &songName)
{
    QString base = songName;
    const int dot = base.lastIndexOf('.');
    if(dot>0)
        base = base.left(dot);

    const QStringList exts = {".jpg",".JPG",".png",".PNG",".jpeg",".JPEG"};

    for(const QString &e : exts)
    {
        const QString path = QString(":/image/%1%2").arg(base,e);
        QPixmap pm(path);
        if(!pm.isNull())
            return pm;
    }

    return QPixmap();
}

void Widget::updateCover()
{
    if(songs.isEmpty())
        return;

    const QSize target = ui->lab_cover->size();
    if(target.width() <= 1 || target.height() <= 1)
        return;

    const QString songName = songs.at(pos_song).s_name;
    const QString key = QString("%1_%2x%3").arg(songName).arg(target.width()).arg(target.height());

    //缓存命中：直接显示
    if(m_coverCache.contains(key))
    {
        ui->lab_cover->setPixmap(m_coverCache.value(key));
        return;
    }

    //==== 原来的圆角矩形封面 ====
    QPixmap result(target);
    result.fill(Qt::transparent);

    QPainter p(&result);
    p.setRenderHint(QPainter::Antialiasing, true);

    QPainterPath path;
    path.addRoundRect(QRect(QPoint(0, 0), target), 12, 12);
    p.setClipPath(path);

    const QPixmap src = findCover(songName);

    if(src.isNull())
    {
        //没有封面图：浅灰底 + 音符
        p.fillRect(QRect(QPoint(0, 0), target), QColor("#eef1f6"));
        p.setPen(QColor("#b8c2d1"));
        p.setFont(QFont("", qMin(target.width(), target.height()) / 4));
        p.drawText(QRect(QPoint(0, 0), target), Qt::AlignCenter, "♪");
    }
    else
    {
        //等比放大填满 + 居中裁剪（不变形）
        QPixmap scaled = src.scaled(target, Qt::KeepAspectRatioByExpanding,
                                    Qt::SmoothTransformation);
        const int x = (scaled.width()  - target.width())  / 2;
        const int y = (scaled.height() - target.height()) / 2;
        p.drawPixmap(0, 0, scaled.copy(x, y, target.width(), target.height()));
    }
    p.end();

    m_coverCache.insert(key, result);
    ui->lab_cover->setPixmap(result);
}


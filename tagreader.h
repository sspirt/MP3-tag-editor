#ifndef TAGREADER_H
#define TAGREADER_H

#include <taglib/fileref.h>
#include <taglib/tag.h>
#include <taglib/mpegfile.h>
#include <taglib/id3v2tag.h>
#include <taglib/id3v2frame.h>
#include <taglib/attachedpictureframe.h>
#include <taglib/id3v2header.h>
#include <QString>
#include <QPixmap>
#include <QBuffer>
#include <QGlobalStatic>

struct Mp3Tags {
    bool valid;
    QString title;
    QString artist;
    QString album;
    QString genre;
    int year;
    int track;
    QString comment;
    QPixmap cover;

    bool operator==(const Mp3Tags &other) const {
        return title == other.title &&
               artist == other.artist &&
               album == other.album &&
               genre == other.genre &&
               year == other.year &&
               track == other.track &&
               comment == other.comment &&
               cover.toImage() == other.cover.toImage();
    }

    bool operator!=(const Mp3Tags &other) const {
        return !(*this == other);
    }
};

Q_GLOBAL_STATIC(Mp3Tags, originalTags);

Mp3Tags readMp3Tags(const QString &file);
void saveMp3Tags(const QString &file, const Mp3Tags tags);

#endif // TAGREADER_H

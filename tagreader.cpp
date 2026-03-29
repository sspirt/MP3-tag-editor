#include "tagreader.h"
#include "systemmessages.h"

Mp3Tags readMp3Tags(const QString &file) {
    TagLib::FileRef f(file.toUtf8().constData());
    if (f.isNull() || !f.tag()) {
        criticalMessage("Ошибка чтения", "Не удалось прочитать теги выбранного файла. Убедитесь, что файл не поврежден и имеет формат MP3.");
        return {};
    } else {
        TagLib::Tag *tag = f.tag();
        auto convert = [](const TagLib::String &s)->QString {
            return QString::fromUtf8(s.to8Bit(true).c_str());
        };
        Mp3Tags tags;
        tags.valid = true;
        tags.title = convert(tag->title());
        tags.artist = convert(tag->artist());
        tags.album = convert(tag->album());
        tags.genre = convert(tag->genre());
        tags.year = (int)tag->year();
        tags.track = (int)tag->track();
        tags.comment = convert(tag->comment());
        try {
            TagLib::MPEG::File m(file.toUtf8().constData());
            TagLib::ID3v2::Tag *id3v2 = m.ID3v2Tag();
            if (id3v2) {
                TagLib::ID3v2::FrameList pics = id3v2->frameList("APIC");
                if (!pics.isEmpty()) {
                    auto *apic = static_cast<TagLib::ID3v2::AttachedPictureFrame*>(pics.front());
                    if (apic) {
                        TagLib::ByteVector picData = apic->picture();
                        QByteArray picBytes(picData.data(), picData.size());
                        tags.cover.loadFromData(picBytes);
                    }
                }
            }
        } catch(...) {
            criticalMessage("Ошибка чтения", "Не удалось отобразить обложку. Возможно, файл был поврежден.");
        }
        return tags;
    }
}

void saveMp3Tags(const QString &file, const Mp3Tags tags) {
    TagLib::MPEG::File m(file.toUtf8().constData(), true);
    if (!m.isOpen()) {
        criticalMessage("Ошибка сохранения", "Не удалось открыть MP3 файл для сохранения изменений. Убедитесь, что выбранный файл существует.");
        return;
    }
    TagLib::Tag *tag = m.tag();
    auto convert = [](const QString &s) {
        return TagLib::String(s.toUtf8().constData(), TagLib::String::UTF8);
    };
    tag->setTitle(convert(tags.title));
    tag->setArtist(convert(tags.artist));
    tag->setAlbum(convert(tags.album));
    tag->setGenre(convert(tags.genre));
    tag->setYear((unsigned int)tags.year);
    tag->setTrack((unsigned int)tags.track);
    tag->setComment(convert(tags.comment));
    try {
        TagLib::ID3v2::Tag *id3v2 = m.ID3v2Tag(true);
        id3v2->removeFrames("APIC");
        if (!tags.cover.isNull()) {
            QByteArray picBytes;
            QBuffer buffer(&picBytes);
            buffer.open(QIODevice::WriteOnly);
            tags.cover.save(&buffer, "PNG");
            buffer.close();
            TagLib::ID3v2::AttachedPictureFrame *apic = new TagLib::ID3v2::AttachedPictureFrame;
            apic->setMimeType(convert("image/png"));
            apic->setPicture(TagLib::ByteVector(picBytes.constData(), picBytes.size()));
            apic->setType(TagLib::ID3v2::AttachedPictureFrame::FrontCover);
            apic->setDescription(convert(""));
            id3v2->addFrame(apic);
        }
    } catch(...) {
        criticalMessage("Ошибка сохранения", "Не удалось записать выбранную обложку в файл.");
    }
    if (!m.save()) {
        criticalMessage("Ошибка сохранения", "Не удалось сохранить теги в открытый MP3 файл.");
    }
}

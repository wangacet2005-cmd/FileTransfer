#pragma once
#include <QString>
#include <QByteArray>
#include <QDataStream>
#include <QIODevice>

namespace Protocol {

// 消息类型
    enum class MessageType : quint8 {
        FileRequest  = 0x01,  // 请求发送文件（发送端→接收端）
        FileAccept   = 0x02,  // 同意接收（接收端→发送端）
        FileReject   = 0x03,  // 拒绝接收
        FileData     = 0x04,  // 文件数据块
        FileComplete = 0x05,  // 传输完成
        FileCancel   = 0x06,  // 取消传输
        ResumeRequest= 0x07,  // 断点续传请求（附带已接收字节数）
    };

// 固定长度包头（12字节）
// | type(1) | reserved(3) | payloadSize(8) |
    struct PacketHeader {
        MessageType type;
        quint8 reserved[3] = {0};
        quint64 payloadSize = 0;  // 后面跟的数据长度

        QByteArray serialize() const {
            QByteArray data;
            QDataStream stream(&data, QIODevice::WriteOnly);
            stream.setByteOrder(QDataStream::BigEndian);
            stream << static_cast<quint8>(type)
                   << reserved[0] << reserved[1] << reserved[2]
                   << payloadSize;
            return data;
        }

        static PacketHeader deserialize(const QByteArray &data) {
            PacketHeader header;
            QDataStream stream(data);
            stream.setByteOrder(QDataStream::BigEndian);
            quint8 t;
            stream >> t >> header.reserved[0] >> header.reserved[1]
                   >> header.reserved[2] >> header.payloadSize;
            header.type = static_cast<MessageType>(t);
            return header;
        }

        static constexpr int SIZE = 12;  // 1 + 3 + 8
    };

// 文件请求的 payload
    struct FileInfo {
        QString fileName;
        quint64 fileSize = 0;
        QByteArray md5;  // 用于校验

        QByteArray serialize() const {
            QByteArray data;
            QDataStream stream(&data, QIODevice::WriteOnly);
            stream << fileName << fileSize << md5;
            return data;
        }

        static FileInfo deserialize(const QByteArray &data) {
            FileInfo info;
            QDataStream stream(data);
            stream >> info.fileName >> info.fileSize >> info.md5;
            return info;
        }
    };

}  // namespace Protocol

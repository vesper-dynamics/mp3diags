// Headless smoke test proving `mp3diags::core` links and scans an MP3 file
// with zero QtWidgets dependency.

#include <QCoreApplication>
#include <QDir>
#include <QFile>
#include <QTemporaryFile>
#include <iostream>
#include <memory>
#include <vector>

#include "Mp3Manip.h"
#include "Notes.h"

int main(int argc, char** argv)
{
    QCoreApplication app(argc, argv);

    QTemporaryFile tmp(QDir::tempPath() + "/mp3diags_core_smoke_XXXXXX.mp3");
    if (!tmp.open())
    {
        std::cerr << "Failed to create temporary MP3 file\n";
        return 1;
    }

    // 256 null bytes followed by 6 valid MPEG1 Layer III 128 kbps 44.1 kHz frames (417 bytes each).
    std::vector<char> data(256, 0x00);
    for (int i = 0; i < 6; ++i)
    {
        std::vector<char> frame(417, 0x00);
        frame[0] = static_cast<char>(0xFF);
        frame[1] = static_cast<char>(0xFB);
        frame[2] = static_cast<char>(0x90);
        frame[3] = static_cast<char>(0x00);
        data.insert(data.end(), frame.begin(), frame.end());
    }
    tmp.write(data.data(), static_cast<qint64>(data.size()));
    tmp.flush();
    const std::string path = tmp.fileName().toStdString();
    tmp.close();

    std::vector<char> readBuffer(65536);
    std::unique_ptr<Mp3Handler> handler(
        Mp3Handler::create(path, false, QualThresholds(), readBuffer));
    if (!handler)
    {
        std::cerr << "Mp3Handler::create returned null\n";
        return 1;
    }

    const auto& streams = handler->getStreams();
    if (streams.size() < 2)
    {
        std::cerr << "Expected at least 2 streams (null + MPEG audio), got " << streams.size() << "\n";
        return 1;
    }

    std::cout << "mp3diags_core smoke test passed (" << streams.size() << " streams, "
              << handler->getNotes().getList().size() << " notes)\n";
    return 0;
}

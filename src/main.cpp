#include <QApplication>
#include <QMessageBox>
#include <QByteArray>
#include <QIcon>
#include <QTranslator>
#include <QLibraryInfo>
#include <exception>
#include <memory>

#include "Cinema.h"
#include "PostgresStorage.h"
#include "mainwindow.h"

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);

    QTranslator qtTranslator;
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
    const QString translationsPath = QLibraryInfo::path(QLibraryInfo::TranslationsPath);
#else
    const QString translationsPath = QLibraryInfo::location(QLibraryInfo::TranslationsPath);
#endif

    if(qtTranslator.load(QStringLiteral("qtbase_ru"), translationsPath))
        app.installTranslator(&qtTranslator);

    QApplication::setWindowIcon(QIcon(QStringLiteral(":/icons/cinema.png")));
    QApplication::setApplicationName(QStringLiteral("Cinema Booking"));

    const QByteArray env = qgetenv("CINEMA_DB_CONNINFO");
    const std::string connectionInfo = env.isEmpty() ? "host=127.0.0.1 port=5432 dbname=cinema_booking connect_timeout=5" : env.toStdString();

    std::unique_ptr<PostgresStorage> storage;
    while(!storage){
        try{
            storage = std::make_unique<PostgresStorage>(connectionInfo);
        }
        catch(const std::exception& error){
            const auto answer = QMessageBox::critical(
                nullptr,
                QStringLiteral("Ошибка подключения"),
                QStringLiteral("Не удалось подключиться к PostgreSQL.\n%1").arg(QString::fromUtf8(error.what())),
                QMessageBox::Retry | QMessageBox::Close, QMessageBox::Retry
            );
            if(answer != QMessageBox::Retry)
                return 1;
        }
    }

    try{
        Cinema cinema(*storage);
        MainWindow window(cinema);
        window.show();

        return app.exec();
    }
    catch(const std::exception& error){
        QMessageBox::critical(nullptr, QStringLiteral("Ошибка"), QString::fromUtf8(error.what()));
        return 1;
    }
}

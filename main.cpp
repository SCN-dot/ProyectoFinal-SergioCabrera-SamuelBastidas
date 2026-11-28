#include "gui/VentanaPrincipal.h"

#include <QApplication>
#include <QMessageBox>
#include <exception>

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);

    try {
        VentanaPrincipal ventana;
        ventana.show();
        return app.exec();
    } catch (const std::exception& ex) {
        QMessageBox::critical(
            nullptr,
            "Error Crítico",
            QString("Se produjo una excepción en tiempo de ejecución:\n%1").arg(ex.what()));
        return 1;
    } catch (...) {
        QMessageBox::critical(
            nullptr,
            "Error Crítico",
            "Se produjo un error inesperado desconocido.");
        return 1;
    }
}

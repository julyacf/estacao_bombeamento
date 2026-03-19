#include <iostream>
#include <string>

using namespace std;

// ===================== CLASSE BASE =====================
class AtivoCampo {
private:
    string tag;
    bool bloqueado;

protected:
    string area;

    void redefinirArea(string novaArea) {
        area = novaArea;
    }

public:
    AtivoCampo(string novaTag, string novaArea)
        : tag(novaTag), bloqueado(false), area(novaArea) {}

    string getTag() const {
        return tag;
    }

    bool estaBloqueado() const {
        return bloqueado;
    }

    void bloquear() {
        bloqueado = true;
    }

    void liberar() {
        bloqueado = false;
    }
};

// ===================== SENSOR NIVEL =====================
class SensorNivel : public AtivoCampo {
private:
    double nivelAtual;
    double limiteAlto;

public:
    SensorNivel(string tag, string area, double limite)
        : AtivoCampo(tag, area), nivelAtual(0.0), limiteAlto(limite) {}

    void atualizarNivel(double novoNivel) {
        if (estaBloqueado()) {
            cout << "Sensor bloqueado, nao pode atualizar nivel.\n";
            return;
        }

        if (novoNivel < 0) {
            cout << "Nivel invalido.\n";
            return;
        }

        nivelAtual = novoNivel;
    }

    void exibirResumo() const {
        cout << "[SensorNivel] " << getTag()
             << " | Area: " << area
             << " | Nivel: " << nivelAtual
             << " | Limite alto: " << limiteAlto << endl;
    }

    friend void inspecionarSensor(const SensorNivel& s);
};

void inspecionarSensor(const SensorNivel& s) {
    cout << "[INSPECAO TECNICA] Nivel=" << s.nivelAtual
         << " | LimiteAlto=" << s.limiteAlto << endl;
}

// ===================== BOMBA DOSADORA =====================
class BombaDosadora : public AtivoCampo {
private:
    double vazaoPercentual;

public:
    BombaDosadora(string tag, string area)
        : AtivoCampo(tag, area), vazaoPercentual(0.0) {}

    void ajustarVazao(double valor) {
        if (estaBloqueado()) {
            cout << "Bomba bloqueada, nao pode alterar vazao.\n";
            return;
        }

        if (valor < 0 || valor > 100) {
            cout << "Vazao invalida (0-100%).\n";
            return;
        }

        vazaoPercentual = valor;
    }

    void exibirResumo() const {
        cout << "[BombaDosadora] " << getTag()
             << " | Area: " << area
             << " | Vazao: " << vazaoPercentual << "%" << endl;
    }
};

// ===================== MAIN =====================
int main() {

    SensorNivel sn("LT-101", "Tanque A", 80.0);
    BombaDosadora bomba("P-201", "Linha 1");

    sn.atualizarNivel(50.0);
    bomba.ajustarVazao(60.0);

    cout << "\n=== RESUMO ===\n\n";

    sn.exibirResumo();
    bomba.exibirResumo();

    cout << "\n=== INSPECAO ===\n\n";
    inspecionarSensor(sn);

    return 0;
}

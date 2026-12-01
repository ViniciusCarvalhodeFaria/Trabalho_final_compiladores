"""Testes de integracao: executa o compilador e verifica diagnosticos e o IR."""
from pathlib import Path
import subprocess
import tempfile
import textwrap
import unittest

from ir_vm import MaquinaIR

ROOT = Path(__file__).resolve().parents[1]
EXE = ROOT / "compilador.exe"
MARCADOR = "===== CODIGO INTERMEDIARIO ====="


class TestCompilador(unittest.TestCase):
    def compilar(self, fonte, stdin=False):
        fonte = textwrap.dedent(fonte).lstrip("\n")
        with tempfile.TemporaryDirectory(prefix="cminus-") as pasta:
            arquivo = Path(pasta) / "teste.cm"
            arquivo.write_text(fonte, encoding="ascii")
            comando = [str(EXE)] if stdin else [str(EXE), str(arquivo)]
            return subprocess.run(comando, input=fonte if stdin else None,
                                  capture_output=True, text=True, timeout=10)

    def validar(self, fonte, esperado, entradas=()):
        resultado = self.compilar(fonte)
        self.assertEqual(resultado.returncode, 0, resultado.stderr)
        self.assertEqual(resultado.stderr, "")
        self.assertIn("===== TABELA DE SIMBOLOS =====", resultado.stdout)
        self.assertIn("===== ARVORE SINTATICA =====", resultado.stdout)
        codigo = resultado.stdout.split(MARCADOR, 1)[1]
        self.assertEqual(MaquinaIR(codigo, entradas).executar(), esperado)
        return resultado.stdout

    def rejeitar(self, fonte, categoria, linha=None, identificador=None):
        resultado = self.compilar(fonte)
        self.assertNotEqual(resultado.returncode, 0)
        self.assertIn("ERRO " + categoria, resultado.stderr)
        self.assertNotIn(MARCADOR, resultado.stdout)
        if linha is not None: self.assertIn("LINHA: " + str(linha), resultado.stderr)
        if identificador is not None: self.assertIn("``" + identificador + "''", resultado.stderr)
        return resultado.stderr

    def test_programa_original(self):
        self.validar((ROOT / "teste.cm").read_text(), [20], range(10, 20))

    def test_fatorial_recursivo(self):
        self.validar((ROOT / "exemplos/fatorial.cm").read_text(), [120], [5])

    def test_escopos_e_vetores(self):
        saida = self.validar((ROOT / "exemplos/escopos.cm").read_text(), [30, 7])
        self.assertRegex(saida, r"x@s0")
        self.assertRegex(saida, r"x@s[1-9]")

    def test_vetor_por_referencia(self):
        self.validar("""
            void muda(int v[]) { v[0] = 9; }
            void main(void) { int v[1]; v[0] = 2; muda(v); output(v[0]); }
        """, [9])

    def test_precedencia_e_associatividade(self):
        self.validar("""
            void main(void) {
                output(1 + 2 * 3); output((1 + 2) * 3);
                output(10 - 3 - 2); output(20 / 3 / 2);
            }
        """, [7, 9, 5, 3])

    def test_todos_relacionais(self):
        self.validar("""
            void main(void) {
                output(1 < 2); output(2 <= 2); output(3 > 2);
                output(3 >= 3); output(4 == 4); output(4 != 4);
            }
        """, [1, 1, 1, 1, 1, 0])

    def test_dangling_else_e_comandos_vazios(self):
        self.validar("""
            void main(void) {
                ; {} if (1) if (0) output(1); else output(2);
                output(3); return;
            }
        """, [2, 3])

    def test_preserva_valores_com_efeitos_colaterais(self):
        self.validar("""
            int junta(int a, int b) { return a * 10 + b; }
            void main(void) {
                int x; int v[2]; int i;
                x = 1; output(x + (x = 2));
                x = 1; output(junta(x, x = 2));
                i = 0; v[i] = (i = 1); output(v[0]); output(i);
                output(x = x = 5);
            }
        """, [3, 12, 1, 1, 5])

    def test_chamadas_aninhadas(self):
        self.validar("""
            int soma(int a, int b) { return a + b; }
            void main(void) { output(soma(soma(1, 2), soma(3, 4))); }
        """, [10])

    def test_comentarios_e_prefixo_de_keyword(self):
        self.validar("""
            /* comentario com ** e / e palavras-chave */
            void main(void) { int inteiro; inteiro = 7; /* outro */ output(inteiro); }
        """, [7])

    def test_retorno_em_laco_constante(self):
        self.validar("int f(void) { while (1) return 3; } void main(void) { output(f()); }", [3])

    def test_fluxo_com_condicoes_constantes(self):
        self.validar("int f(void) { if (1 < 2) return 4; } void main(void) { output(f()); }", [4])
        self.validar("int f(void) { while (1) {} } void main(void) {}", [])
        self.rejeitar("int f(void) { while (0) return 1; } void main(void) {}", "SEMANTICO")

    def test_entrada_padrao(self):
        resultado = self.compilar("void main(void) {}", stdin=True)
        self.assertEqual(resultado.returncode, 0, resultado.stderr)

    def test_erros_lexicos(self):
        casos = [
            ("void main(void) {\n@\n}", 2, "@"),
            ("void main(void) {}\n/* sem fim", 2, "/*"),
            ("void main(void) { int x1; }", 1, "x1"),
            ("void main(void) { int _x; }", 1, "_x"),
            ("void main(void) { output(12abc); }", 1, "12abc"),
            ("void main(void) { output(99999999999999999999999); }", 1, "99999999999999999999999"),
        ]
        for fonte, linha, lexema in casos:
            with self.subTest(lexema=lexema): self.rejeitar(fonte, "LEXICO", linha, lexema)

    def test_erros_sintaticos(self):
        for fonte in ["void main(void) { int x x = 1; }", "void main(void) { output(1);", ""]:
            with self.subTest(fonte=fonte): self.rejeitar(fonte, "SINTATICO")

    def test_recuperacao_sintatica(self):
        erros = self.rejeitar("void main(void) { int x; x = ; x = ; }", "SINTATICO")
        self.assertGreaterEqual(erros.count("ERRO SINTATICO"), 2)

    def test_linhas_multilinha(self):
        self.rejeitar("void main(void) {\n/* uma\nduas */\nausente\n= 1;\n}", "SEMANTICO", 4, "ausente")
        self.rejeitar("void main(void) {\nreturn\n1;\n}", "SEMANTICO", 2, "main")
        self.rejeitar("void main(void) {\nint x;\nx =\n;\n}", "SINTATICO", 4)

    def test_erros_semanticos(self):
        casos = {
            "nao declarada": "void main(void) { x = 1; }",
            "duplicada": "void main(void) { int x; int x; }",
            "parametro duplicado": "int f(int x, int x) { return x; } void main(void) {}",
            "parametro e local": "int f(int x) { int x; return 0; } void main(void) {}",
            "fora do escopo": "void main(void) { { int x; x = 1; } output(x); }",
            "variavel void": "void x; void main(void) {}",
            "parametro void": "void f(void x) {} void main(void) {}",
            "tamanho zero": "int v[0]; void main(void) {}",
            "escalar indexado": "void main(void) { int x; x[0] = 1; }",
            "indice void": "void main(void) { int v[1]; v[output(0)] = 1; }",
            "atribuicao vetor": "void main(void) { int v[1]; v = 1; }",
            "operacao vetor": "void main(void) { int v[1]; output(v + 1); }",
            "condicao vetor": "void main(void) { int v[1]; if (v) ; }",
            "expressao vetor": "void main(void) { int v[1]; v; }",
            "atribuicao void": "void main(void) { int x; x = output(1); }",
            "retorno void com valor": "void main(void) { return 1; }",
            "retorno int vazio": "int f(void) { return; } void main(void) {}",
            "retorno vetor": "int f(int v[]) { return v; } void main(void) {}",
            "sem retorno": "int f(void) {} void main(void) {}",
            "caminho sem retorno": "int f(int x) { if (x) return 1; } void main(void) {}",
            "chamada de variavel": "void main(void) { int x; x(); }",
            "funcao sem chamada": "int f(void) { return 0; } void main(void) { output(f); }",
            "argumento ausente": "int f(int x) { return x; } void main(void) { f(); }",
            "vetor exigido": "int f(int v[]) { return v[0]; } void main(void) { f(1); }",
            "escalar exigido": "int f(int x) { return x; } void main(void) { int v[1]; f(v); }",
            "input com argumento": "void main(void) { input(1); }",
            "output sem argumento": "void main(void) { output(); }",
            "output com dois": "void main(void) { output(1, 2); }",
            "output de vetor": "void main(void) { int v[1]; output(v); }",
            "embutida redefinida": "int input(void) { return 1; } void main(void) {}",
            "declaracao posterior": "int f(void) { return g(); } int g(void) { return 1; } void main(void) {}",
            "main ausente": "int x;",
            "main variavel": "int main;",
            "main int": "int main(void) { return 0; }",
            "main com parametro": "void main(int x) {}",
            "main nao e ultimo": "void main(void) {} int x;",
        }
        for nome, fonte in casos.items():
            with self.subTest(caso=nome): self.rejeitar(fonte, "SEMANTICO")

    def test_arquivo_inexistente(self):
        resultado = subprocess.run([str(EXE), str(ROOT / "nao-existe.cm")], capture_output=True, text=True)
        self.assertNotEqual(resultado.returncode, 0)
        self.assertNotIn(MARCADOR, resultado.stdout)


if __name__ == "__main__":
    unittest.main(verbosity=2)

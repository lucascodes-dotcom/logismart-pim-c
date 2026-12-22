"""Testes de integração do menu com entradas simuladas e limite de tempo."""
from pathlib import Path
import subprocess
import tempfile
import unittest


class LogiSmart(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        pasta = tempfile.TemporaryDirectory()
        cls.addClassCleanup(pasta.cleanup)
        cls.programa = Path(pasta.name) / "logismart.exe"
        fonte = Path(__file__).with_name("logismart_pim_corrigido.c")
        subprocess.run(["gcc", "-std=c11", "-Wall", "-Wextra", "-Werror",
                        fonte, "-o", cls.programa], check=True)

    def executar(self, entrada):
        return subprocess.run([self.programa], input=entrada, text=True, timeout=3,
                              capture_output=True, check=True).stdout

    def test_filtrar_rota(self):
        saida = self.executar("7\n2\n\n7\n10\n\n0")
        self.assertIn("Cod.: 1002", saida)
        self.assertNotIn("Cod.: 1001", saida)
        self.assertIn("Nenhuma entrega na rota 10", saida)

    def test_desempenho_apos_atualizacao(self):
        saida = self.executar("1\nA\nSP\n1\n0\n\n6\n\n3\n1004\n1\n\n6\n\n0")
        linhas = [[campo.strip() for campo in linha.split("|")]
                  for linha in saida.splitlines() if linha.startswith("   1 |")]
        self.assertEqual(linhas, [["1", "2", "1", "1", "0", "50.0%"],
                                  ["1", "2", "2", "0", "0", "100.0%"]])

    def test_limite_de_cadastros(self):
        saida = self.executar("1\nA\nSP\n10\n1,00\n\n" * 97 + "1\n\n4\n\n0")
        self.assertIn("Limite de 100 entregas atingido", saida)
        self.assertIn("Total de entregas: 100", saida)

    def test_fim_de_entrada(self):
        for entrada in ("", "1\n", "1\nLoja\nSP\n", "3\n1002", "2\n"):
            self.assertNotIn("cadastrada como", self.executar(entrada))

    def test_validacao(self):
        saida = self.executar("2abc\n1\n   \n" + "x" * 100 +
                              "\n Loja \nSP\n11\n2\nnan\ninf\n-1\n0,001\n9999999999999\n5,6\n\n2\n\n0")
        self.assertEqual(saida.count("Frete invalido"), 5)
        self.assertEqual(saida.count("Preencha o campo"), 2)
        self.assertEqual(saida.count("Digite um inteiro"), 2)
        self.assertIn("Cliente: Loja | Destino: SP", saida)
        self.assertIn("Frete: R$ 5,60", saida)

    def test_contabiliza_apenas_concluidas(self):
        saida = self.executar("1\nA\nSP\n2\n0.01\n\n4\n\n3\n1004\n1\n\n4\n\n0")
        self.assertIn("concluidas: R$ 120,50", saida)
        self.assertIn("concluidas: R$ 120,51", saida)
        self.assertIn("Percentual concluido: 50.0%", saida)


if __name__ == "__main__":
    unittest.main()

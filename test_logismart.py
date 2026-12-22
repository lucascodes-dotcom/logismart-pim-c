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

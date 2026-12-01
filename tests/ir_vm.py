"""Interpretador pequeno usado apenas para validar o codigo intermediario nos testes."""
import re


class MaquinaIR:
    def __init__(self, codigo, entradas=()):
        self.globais = {}
        self.funcoes = {}
        self.entradas = iter(entradas)
        self.saidas = []
        self.passos = 0
        self.entrada = "main"
        corpo = None
        for linha in codigo.splitlines():
            linha = linha.strip()
            if not linha:
                continue
            if linha.startswith("entry "):
                self.entrada = linha.split()[1]
            elif linha.startswith("func "):
                corpo = []
                self.funcoes[linha[5:-1]] = corpo
            elif linha == "endfunc":
                corpo = None
            elif corpo is not None:
                corpo.append(linha)
            elif linha.startswith("global "):
                self.declarar(self.globais, linha[7:], global_=True)
            else:
                raise AssertionError("Instrucao global desconhecida: " + linha)

    @staticmethod
    def declarar(memoria, texto, global_=False):
        vetor = re.fullmatch(r"([^\[]+)\[(\d+)\]", texto)
        if vetor:
            memoria[vetor[1]] = [0 if global_ else None] * int(vetor[2])
        else:
            memoria[texto] = 0 if global_ else None

    def ler(self, texto, locais):
        if re.fullmatch(r"-?\d+", texto):
            return int(texto)
        vetor = re.fullmatch(r"([^\[]+)\[(.+)\]", texto)
        if vetor:
            dados = self.ler(vetor[1], locais)
            indice = self.ler(vetor[2], locais)
            assert 0 <= indice < len(dados), "Indice invalido no IR"
            valor = dados[indice]
        else:
            valor = locais[texto] if texto in locais else self.globais[texto]
        assert valor is not None, "Leitura de valor nao inicializado: " + texto
        return valor

    def escrever(self, destino, valor, locais):
        vetor = re.fullmatch(r"([^\[]+)\[(.+)\]", destino)
        if vetor:
            dados = self.ler(vetor[1], locais)
            indice = self.ler(vetor[2], locais)
            assert 0 <= indice < len(dados), "Indice invalido no IR"
            dados[indice] = valor
        elif destino in self.globais:
            self.globais[destino] = valor
        else:
            assert destino in locais or re.fullmatch(r"t\d+", destino), destino
            locais[destino] = valor

    @staticmethod
    def operar(a, op, b):
        if op == "+": return a + b
        if op == "-": return a - b
        if op == "*": return a * b
        if op == "/": return (abs(a) // abs(b)) * (-1 if (a < 0) != (b < 0) else 1)
        if op == "<": return int(a < b)
        if op == "<=": return int(a <= b)
        if op == ">": return int(a > b)
        if op == ">=": return int(a >= b)
        if op == "==": return int(a == b)
        if op == "!=": return int(a != b)
        raise AssertionError("Operador desconhecido: " + op)

    def chamar(self, nome, argumentos):
        corpo = self.funcoes[nome]
        rotulos = {linha[:-1]: i for i, linha in enumerate(corpo) if linha.endswith(":")}
        locais, pendentes = {}, []
        parametro = 0
        pc = 0
        while pc < len(corpo):
            self.passos += 1
            assert self.passos < 100000, "Possivel laco infinito no IR"
            linha = corpo[pc]
            pc += 1
            if linha.endswith(":"):
                continue
            if linha.startswith("local "):
                self.declarar(locais, linha[6:])
                continue
            if linha.startswith("receive "):
                destino = linha[8:].removesuffix("[]")
                locais[destino] = argumentos[parametro]
                parametro += 1
                continue
            if linha.startswith("param "):
                pendentes.append(self.ler(linha[6:], locais))
                continue
            if linha.startswith("ifFalse "):
                _, valor, _, rotulo = linha.split()
                if not self.ler(valor, locais): pc = rotulos[rotulo]
                continue
            if linha.startswith("goto "):
                pc = rotulos[linha[5:]]
                continue
            if linha.startswith("output "):
                self.saidas.append(self.ler(linha[7:], locais))
                continue
            if linha == "return" or linha.startswith("return "):
                assert not pendentes, "Parametros sem chamada"
                return None if linha == "return" else self.ler(linha[7:], locais)
            chamada = re.fullmatch(r"(?:(\w+) = )?call (\w+), (\d+)", linha)
            if chamada:
                destino, funcao, quantidade = chamada.groups()
                quantidade = int(quantidade)
                assert len(pendentes) == quantidade, "Numero de parametros incorreto no IR"
                valor = self.chamar(funcao, pendentes[:])
                pendentes.clear()
                if destino: self.escrever(destino, valor, locais)
                continue
            destino, expr = linha.split(" = ", 1)
            if expr == "input":
                valor = next(self.entradas)
            elif len(expr.split()) == 3:
                a, op, b = expr.split()
                valor = self.operar(self.ler(a, locais), op, self.ler(b, locais))
            else:
                valor = self.ler(expr, locais)
            self.escrever(destino, valor, locais)
        raise AssertionError("Funcao terminou sem return: " + nome)

    def executar(self):
        self.chamar(self.entrada, [])
        return self.saidas

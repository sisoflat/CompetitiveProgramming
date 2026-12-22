import re


TOKEN_PATTERN = re.compile(
    r"\s*(\&\&|\|\||[!()]|[A-Za-z0-9_][A-Za-z0-9_-]*)"
)


class QuerySyntaxError(ValueError):
    """検索式の構文エラー。"""


def tokenize(expression):
    """検索式をトークン列に変換する。"""
    tokens = []
    position = 0

    while position < len(expression):
        if expression[position:].isspace():
            break

        match = TOKEN_PATTERN.match(expression, position)

        if match is None:
            raise QuerySyntaxError(
                f"Unexpected character at position {position + 1}: "
                f"{expression[position]!r}"
            )

        tokens.append(match.group(1))
        position = match.end()

    if not tokens:
        raise QuerySyntaxError("Search expression is empty.")

    return tokens


class Parser:
    def __init__(self, tokens):
        self.tokens = tokens
        self.position = 0

    def current(self):
        if self.position >= len(self.tokens):
            return None

        return self.tokens[self.position]

    def consume(self, expected=None):
        token = self.current()

        if token is None:
            raise QuerySyntaxError(
                "Unexpected end of expression."
            )

        if expected is not None and token != expected:
            raise QuerySyntaxError(
                f"Expected {expected!r}, got {token!r}."
            )

        self.position += 1
        return token

    def parse(self):
        result = self.parse_or()

        if self.current() is not None:
            raise QuerySyntaxError(
                f"Unexpected token: {self.current()!r}."
            )

        return result

    def parse_or(self):
        """ORは最も優先順位が低い。"""
        node = self.parse_and()

        while self.current() == "||":
            self.consume("||")
            right = self.parse_and()
            node = ("or", node, right)

        return node

    def parse_and(self):
        """ANDはORより優先順位が高い。"""
        node = self.parse_unary()

        while self.current() == "&&":
            self.consume("&&")
            right = self.parse_unary()
            node = ("and", node, right)

        return node

    def parse_unary(self):
        """NOTは最も優先順位が高い。"""
        if self.current() == "!":
            self.consume("!")
            return ("not", self.parse_unary())

        return self.parse_primary()

    def parse_primary(self):
        token = self.current()

        if token is None:
            raise QuerySyntaxError(
                "Expected a tag or parenthesized expression."
            )

        if token == "(":
            self.consume("(")
            node = self.parse_or()

            if self.current() != ")":
                raise QuerySyntaxError(
                    "Missing closing parenthesis ')'."
                )

            self.consume(")")
            return node

        if token in ("&&", "||", ")"):
            raise QuerySyntaxError(
                f"Unexpected token: {token!r}."
            )

        self.consume()
        return ("atom", token)


def parse_expression(expression):
    """検索式をASTに変換する。"""
    if not isinstance(expression, str):
        raise QuerySyntaxError("Expression must be a string.")

    return Parser(tokenize(expression)).parse()


def evaluate_expression(node, predicate):
    """ASTを評価する。predicate(atom)で各条件を判定する。"""
    operator = node[0]

    if operator == "atom":
        return bool(predicate(node[1]))

    if operator == "not":
        return not evaluate_expression(node[1], predicate)

    if operator == "and":
        return (
            evaluate_expression(node[1], predicate)
            and evaluate_expression(node[2], predicate)
        )

    if operator == "or":
        return (
            evaluate_expression(node[1], predicate)
            or evaluate_expression(node[2], predicate)
        )

    raise ValueError(f"Unknown expression node: {operator}")

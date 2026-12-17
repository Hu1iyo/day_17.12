ALLOWED_TYPES = {"income", "expense"}
def validate_transaction(title: str, amount: float, category: str, tx_type: str) -> tuple[bool, str]:
    if not title or not title.strip():
        return False, "Ошибка: название операции не может быть пустым."
    if amount <= 0:
        return False, "Ошибка: сумма должна быть строго больше нуля."
    # TODO: Добавьте проверку category (не пустая) и tx_type (входит в ALLOWED_TYPES)
    return True, "OK"
from typing import List, Dict
from models import Transaction
def expenses_by_category(transactions: List[Transaction]) -> Dict[str, float]:
    summary: Dict[str, float] = {}
    for tx in transactions:
        if tx.tx_type == "expense":
            summary[tx.category] = summary.get(tx.category, 0.0) + tx.amount
    return summary
# TODO: Реализуйте calculate_totals(transactions) -> dict с ключами "income", "expense", "balance"
# 30 · NLP: triage operator notes

![Flow from bounded notes through normalization and scoring to a routed label](lab/flow.svg)

Flow: Bound note | Normalize tokens | Score each label | Route or review

Start with an explainable baseline before using an AI model to route incident text.
Here the function returns a label only if one rule wins. A tie or unknown note is
sent to human review, not silently forced into a category.

```sh
python lab/block.py
python -m unittest discover -s lab -v
```

Expect `network`, `power`, and `needs review`. Copy `lab/block.py` and adapt
`RULES` to your project. `classify(note)` returns a label or `None` plus per-class
hit counts. It rejects non-text and text above 4,096 characters. Normalization
folds casing and width; tokens are matched as whole words; repeat hits do not
inflate a score.

**Try it:** add two labeled examples with ambiguous meanings and decide whether
they should abstain. Test against annotated, de-identified deployment notes. This
exercise is English-keyword triage, not semantic understanding, Bengali
tokenization, safety classification, or an automated equipment decision.

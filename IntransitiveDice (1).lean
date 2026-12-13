/-!
# A 19-die solution to the four-player intransitive dice problem

19 dice with 18 faces each, using the numbers 1 to 342 once each.
Whatever dice three opponents hold, some die beats all three.
Lean 4, no Mathlib needed.
-/

set_option maxRecDepth 100000

/-- The spreadsheet, exactly as typed: 18 rows by 19 columns (A to S). -/
def table : List (List Nat) := [
  [ 6,  7,  8,  9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19,  1,  2,  3,  4,  5],
  [ 6,  4,  2, 19, 17, 15, 13, 11,  9,  7,  5,  3,  1, 18, 16, 14, 12, 10,  8],
  [ 6,  3, 19, 16, 13, 10,  7,  4,  1, 17, 14, 11,  8,  5,  2, 18, 15, 12,  9],
  [ 6, 10, 14, 18,  3,  7, 11, 15, 19,  4,  8, 12, 16,  1,  5,  9, 13, 17,  2],
  [ 6, 11, 16,  2,  7, 12, 17,  3,  8, 13, 18,  4,  9, 14, 19,  5, 10, 15,  1],
  [ 6, 12, 18,  5, 11, 17,  4, 10, 16,  3,  9, 15,  2,  8, 14,  1,  7, 13, 19],
  [ 6, 13,  1,  8, 15,  3, 10, 17,  5, 12, 19,  7, 14,  2,  9, 16,  4, 11, 18],
  [ 6, 17,  9,  1, 12,  4, 15,  7, 18, 10,  2, 13,  5, 16,  8, 19, 11,  3, 14],
  [ 6, 15,  5, 14,  4, 13,  3, 12,  2, 11,  1, 10, 19,  9, 18,  8, 17,  7, 16],
  [14, 15, 16, 17, 18, 19,  1,  2,  3,  4,  5,  6,  7,  8,  9, 10, 11, 12, 13],
  [14, 12, 10,  8,  6,  4,  2, 19, 17, 15, 13, 11,  9,  7,  5,  3,  1, 18, 16],
  [14, 11,  8,  5,  2, 18, 15, 12,  9,  6,  3, 19, 16, 13, 10,  7,  4,  1, 17],
  [14, 18,  3,  7, 11, 15, 19,  4,  8, 12, 16,  1,  5,  9, 13, 17,  2,  6, 10],
  [14, 19,  5, 10, 15,  1,  6, 11, 16,  2,  7, 12, 17,  3,  8, 13, 18,  4,  9],
  [14,  1,  7, 13, 19,  6, 12, 18,  5, 11, 17,  4, 10, 16,  3,  9, 15,  2,  8],
  [14,  2,  9, 16,  4, 11, 18,  6, 13,  1,  8, 15,  3, 10, 17,  5, 12, 19,  7],
  [14,  6, 17,  9,  1, 12,  4, 15,  7, 18, 10,  2, 13,  5, 16,  8, 19, 11,  3],
  [14,  4, 13,  3, 12,  2, 11,  1, 10, 19,  9, 18,  8, 17,  7, 16,  6, 15,  5]
]

/-- Die `n` is column `n`, with `19 * row` added (rows counted from 0). -/
def dice : List (List Nat) :=
  (List.range 19).map fun c =>
    (List.range 18).map fun r => 19 * r + (table.getD r []).getD c 0

/-- The faces of die `i`. -/
def die (i : Fin 19) : List Nat := dice.getD i.val []

/-- How many of the face pairs are won by `a` against `b`. -/
def wins (a b : List Nat) : Nat :=
  a.foldl (fun n x => n + b.countP (fun y => decide (y < x))) 0

/-- `a` beats `b` if it wins more than half of all face pairs. -/
def Beats (i j : Fin 19) : Prop :=
  (die i).length * (die j).length < 2 * wins (die i) (die j)

instance (i j : Fin 19) : Decidable (Beats i j) :=
  inferInstanceAs (Decidable (_ < _))

/-- There are 19 dice, each with 18 faces. -/
theorem shape : dice.length = 19 ∧ ∀ d ∈ dice, d.length = 18 := by decide

/-- Every number from 1 to 342 appears on some face (so each appears exactly once). -/
theorem all_faces : ∀ n : Fin 342, n.val + 1 ∈ dice.flatten := by decide

/-- The four-player property. -/
theorem four_player :
    ∀ i j k : Fin 19, ∃ d : Fin 19, Beats d i ∧ Beats d j ∧ Beats d k := by
  decide +kernel

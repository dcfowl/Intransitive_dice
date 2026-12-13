/-!
# A 19-die solution to the four-player intransitive dice problem

19 dice with 18 faces each, using the numbers 1 to 342 once each.
Whatever dice three opponents hold, some die beats all three.
Lean 4, no Mathlib needed.
-/

set_option maxRecDepth 100000

/-- The dice. Entry `n` of the list is die `n` (counting from 0). -/
def dice : List (List Nat) := [
  [6, 25, 44, 63, 82, 101, 120, 139, 158, 185, 204, 223, 242, 261, 280, 299, 318, 337],
  [7, 23, 41, 67, 87, 107, 127, 150, 167, 186, 202, 220, 246, 266, 267, 287, 310, 327],
  [8, 21, 57, 71, 92, 113, 115, 142, 157, 187, 200, 217, 231, 252, 273, 294, 321, 336],
  [9, 38, 54, 75, 78, 100, 122, 134, 166, 188, 198, 214, 235, 257, 279, 301, 313, 326],
  [10, 36, 51, 60, 83, 106, 129, 145, 156, 189, 196, 211, 239, 262, 285, 289, 305, 335],
  [11, 34, 48, 64, 88, 112, 117, 137, 165, 190, 194, 227, 243, 248, 272, 296, 316, 325],
  [12, 32, 45, 68, 93, 99, 124, 148, 155, 172, 192, 224, 247, 253, 278, 303, 308, 334],
  [13, 30, 42, 72, 79, 105, 131, 140, 164, 173, 209, 221, 232, 258, 284, 291, 319, 324],
  [14, 28, 39, 76, 84, 111, 119, 151, 154, 174, 207, 218, 236, 263, 271, 298, 311, 333],
  [15, 26, 55, 61, 89, 98, 126, 143, 163, 175, 205, 215, 240, 249, 277, 286, 322, 342],
  [16, 24, 52, 65, 94, 104, 133, 135, 153, 176, 203, 212, 244, 254, 283, 293, 314, 332],
  [17, 22, 49, 69, 80, 110, 121, 146, 162, 177, 201, 228, 229, 259, 270, 300, 306, 341],
  [18, 20, 46, 73, 85, 97, 128, 138, 171, 178, 199, 225, 233, 264, 276, 288, 317, 331],
  [19, 37, 43, 58, 90, 103, 116, 149, 161, 179, 197, 222, 237, 250, 282, 295, 309, 340],
  [1, 35, 40, 62, 95, 109, 123, 141, 170, 180, 195, 219, 241, 255, 269, 302, 320, 330],
  [2, 33, 56, 66, 81, 96, 130, 152, 160, 181, 193, 216, 245, 260, 275, 290, 312, 339],
  [3, 31, 53, 70, 86, 102, 118, 144, 169, 182, 191, 213, 230, 265, 281, 297, 323, 329],
  [4, 29, 50, 74, 91, 108, 125, 136, 159, 183, 208, 210, 234, 251, 268, 304, 315, 338],
  [5, 27, 47, 59, 77, 114, 132, 147, 168, 184, 206, 226, 238, 256, 274, 292, 307, 328]
]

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

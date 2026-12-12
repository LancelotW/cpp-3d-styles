# Five decisions at the rostrum

The conductor has two jobs. He has to keep the room together and he would very much like to tell one member of the audience to stop eating. The comedy lives in the interval between those impulses.

Times below are seconds on the **stage clock** in `stage/maestro`. The released edit uses portions of these takes. See [the cut](CUT.md) for the screen times of the turn.

| Take | Look for | Where to change it |
|---|---|---|
| Listen · 10–14 | The sound has reached the back of his head before he can admit it. A curl rises and one shoulder follows. The original take even gives the baton a decaying vibration in a steady grip. The current ear shot begins at stage second 12, after the vibration. | `pose.h`, `silver.h`, `partitura.h` |
| Turn · 26–32 | The eyes lift before the turn finishes. At 30.833 the stick points to a particular seat. At 31.63 the other palm has opened. A reprimand has become an invitation. Keeping the point in place lets the spectator read just the change in the palm. | `partitura.h`, `pose.h`, `gesture.h` |
| Nod · 36–40 | Look for the eyes checking that she understood. The head dips. Only then does the reach open out to include the players. Each eyebrow has its own job. | `regard.h`, `pose.h` |
| Waltz · 46–50 | The actor takes a fresh pose on every exposure for the fast passage. The baton rebounds through the beat. The coat catches up. The gesture aimed at the desks gets an answer from the box. | `partitura.h`, `gesture.h`, `../main.cpp` |
| Defeat · 65–68 | His eyes dart at 65.08–65.24. The hands still insist on triumph until 66.17. His lids close around 66.5. The wrist gives way, though the fingers never let go. | `pose.h`, `regard.h`, `partitura.h` |

## What to borrow

Give the performer something they are determined to keep doing. Then decide which part betrays them. Write those two movements separately and give the viewer an angle where both can be read. A clear silhouette, the right joint overlap and a target in the set help far more than putting the same expression in every feature.

In [*The Flying Bellinis*](../film21/) a smile is held a little too long as the towel sags. The man who is supposed to be reassuring his son has just discovered he will have to climb the tower.

## Check the movement

Run `sh stage/maestro/check.sh` from the film 08 directory. The geometry rehearsal covers 888 exposures and 492 poses, including support, grip, gaze and repeatability checks. It can catch a moving shoe or a baton outside the grasp. To judge whether the invitation reads, screen the turn with the preceding views of the player and the royal box.

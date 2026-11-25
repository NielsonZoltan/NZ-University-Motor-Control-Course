---
tags: [concept, method]
status: seed
---
# Reading Datasheet Ratings

## The idea
A datasheet number is only true under the conditions printed next to it. Most mistakes come from using a number
outside its conditions.

**Rules to memorise:**
- **Every number has conditions.** Read the "Test Conditions" column (temperature, voltage, current, gate drive,
  external parts) before you use a value.
- **Typical vs max:** typical is what an average part does. Max (or min) is the guaranteed limit. **Design to the
  guaranteed limit,** for example max R_θJC and max R_DS(on).
- **Absolute maximum ratings are limits, not operating points.** The part survives at them but isn't meant to run there.
  The rigid board's 750 V rating is a limit; its working bus is 270 V.
- **"T_C = 25 °C" means a perfect heatsink.** Ratings quoted at that temperature (P_tot, I_D) are best cases. Look for
  the derated line too, such as I_D at T_C = 100 °C.
- **Read the footnotes.** They hold things like "limited by bond wires" (I_D) and "energies include the snubber"
  (E_on/E_off).
- **Units get mangled when copied.** µ and Ω often vanish from text pasted out of a PDF, so 220 µJ turns into "220 J".
- **Note the revision.** Store the PDF with its revision in the name, and cite the document number when you use a fact.

## Why it matters
The same datasheet supports both the 375 W and the 3 W answer. The difference is entirely which conditions you apply.

## In our designs
See [[Thermal Resistance]] (P_tot at T_C = 25 °C), [[Conduction Loss]] (hot and max R_DS(on)) and [[Switching Loss]]
(400 V / 70 A test point, snubber included).

## Check yourself
- The FET's I_D is 106 A. Under what condition, and what limits it?
- Why use max R_θJC instead of typical?
- Name two places in the rigid FET datasheet where a footnote changes how you'd use the number.

## My notes


## Sources
- onsemi UJ4SC075009B7S/D Rev. 2 (Maximum Ratings notes 1–3; dynamic notes 4–5).
- NZ Datasheets store README (naming and revision rules).

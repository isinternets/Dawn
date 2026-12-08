# Character creation and deletion

A fresh account starts with no characters and the player makes them through the
game's own creator. Opcode 501 carried the request but was answered with the
selected character's id and its body was never read, so the creator could not
produce a character; opcode 502 had no handler at all.

## Create (501)

The request body is a big-endian bitstream with no byte alignment. Race (2 bits)
sits at bit 7, gender (1 bit) at bit 17 and class (2 bits) at bit 25, each behind
a presence byte carrying a `+0x80` bias. The authored appearance header follows
as 36 bytes in record order, its 16-bit fields biased by `+0x8000`. A payload
that is short, clears a presence bit, or carries an out-of-range value is refused
without changing state.

The character is copied from the seed account's template for the requested class
(`initialAccount`), because that row carries the level, progressions and gear the
opening expects; a blank record at level 1 does not survive the first cutscene.
Equipment and inventory keep the template's definitions, levels and sockets but
take fresh instance identities. `account::valid` rejects duplicate instance ids,
and two characters must not share one item.

The new character is selected as it is created. Dawn's Family-0 resync cannot
build an appearance frame without a selected character, so an unselected creation
left the roster update aborting and the new card never rendered. The shared
opening flag and objective banks are added from `initialUnlocks` before the
cutscene checks them, and the roster commit is the only publish.

## Delete (502)

The character is removed and, when it was the pick, another one becomes the pick
before the commit. `commit_roster` removes the deleted character's durable flags,
objectives and progressions, missions and reward debts in the same transaction,
so a later login cannot resurrect progress for a slot that no longer exists.
`write_account` rewrites the inventory tables from the committed state, so no
character-owned item row survives the character.

## Roster order

The client addresses character slots by SOID: the Family-4 select and the
character encode both read the roster by key. A save written before the roster
was kept ordered, or a seed whose rows are in another order, left every select
and encode failing except by luck. Both the account roster and the unlock banks
are sorted by SOID once at load, before anything derives roster or spawn state.

## Banner anchor

The banner refresh takes its snapshot in the short window its subscription opens,
and it needs a selected character to build an appearance frame. When nothing is
picked — a fresh account, or a delete that removed the pick — the refresh anchors
on the first character and presents it as selected in the appearance after-image.
Without that anchor `prepare_character_appearance_refresh` rejects the frame at
`equip_appearance_selection` and the whole account resync is dropped.

## Scope

Templates come from the seed account, not from a separate settings table, so a
class whose template is missing falls back to the first authored character and a
seed with no characters refuses the creation. Templates are not editable in
`settings.json`.

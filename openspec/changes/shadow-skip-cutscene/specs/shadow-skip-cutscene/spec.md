## ADDED Requirements

### Requirement: The skip mod is opt-in
The `skip_cutscene` mod SHALL default to off. While it is off, movies and
events SHALL skip as stock: only seen ones, on Start.

#### Scenario: Default
- **WHEN** `mods.skip_cutscene.enable` is not set
- **THEN** the mod writes no guest memory and shows no legend

### Requirement: On, unseen scenes skip
Switched on, a press of the skip control or of Start SHALL end the movie
playing, and SHALL end the event playing wherever the game would let a seen
event be skipped.

#### Scenario: The intro film on a new save
- **WHEN** the mod is on and Start is pressed during `E1001.sfd`
- **THEN** the film ends and the first stage loads

Events are untested in story order (design, Risks): the event path has run
once, on an event started by hand.

#### Scenario: A rebound control
- **WHEN** the skip control is bound to `back` and Back is pressed during an
  event the story lets skip
- **THEN** the event ends as on Start, and the title still gets Back

#### Scenario: A scene the story keeps
- **WHEN** an event runs with `[0x54DE01]` clear
- **THEN** no press skips it and no legend is shown

### Requirement: The save is the game's
The mod SHALL NOT write the seen bits at `0x546ED4` and after.

#### Scenario: After a skip
- **WHEN** an event is skipped
- **THEN** its seen bit is the one the game wrote when the event started

### Requirement: The legend
While a skip would work and the `legend` setting is on, the mod SHALL show
"Press <binding> to skip" in its status card, the binding named for the
device in use. Otherwise the card SHALL be empty.

#### Scenario: During the intro film
- **WHEN** the mod is on and `E1001.sfd` plays
- **THEN** the window shows "Press" with the Start glyph and "to skip"

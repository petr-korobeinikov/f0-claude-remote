## REMOVED Requirements

### Requirement: A button's label comes from the layout
**Reason**: That a label is data held beside the action is where the code keeps it, and which suite pins the built-in labels is the code's; no frame changes with either.

**Migration**: `The main screen shows the layout's labels` states what is shown, `main-screen`'s ring gives the built-in labels, and `layout-labels` says what a label is.

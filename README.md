# putla color
a handy command line tool for showing multiple colors in cmd/powershell

# usage
## all available colors
```
black
darkblue
darkgreen
darkcyan
darkred
darkmagenta / darkpurple
darkyellow
gray
darkgray
blue
green
cyan
red
magenta / purple
yellow
white
```

## syntax
### example 1, simple color change
```batchfile
putla [white]this is a white text[/white] while this is the default color text. [purple]pretty cool, right?[/purple]
```

### example 2, background color mixed with regular coloring
```batchfile
putla [black bg=white]this one has black text with white background.[/bg] [magenta background=yellow]you'll get the point.[/background] [cyan]now for the text without background color.[/cyan] don't forget the default color!
```

# Webserver

## Formatter
```sh
find . -type f \( -name "*.c" -o -name "*.h" \) -exec astyle --style=google --indent=spaces=4 --suffix=none {} +
```

## What is this Project?

This Webserver is a proof of concept i would like to say, what it does is that you have the server as a executable  and your routes.lua file where you can config the paths and port.

The paths give their data with other languages, so you could have a typescript project setup and then a file named "hello-world.ts" and then could make a route out of it like this:

```lua
routes = {
  ["/"] = { 
    cmd = "bun src/hello-world.ts",
    content_type = "text/plain; charset=utf-8"
  }
}
```

I dont reccomend this in production because i cant ensure the safety of this webserver, its a nice proof of concept and could be built on.

## How do i use it 

You just have your workspace in any language (likely interpreted but compiled should also be possible) have the webserver and the routes.lua file in the same folder and then you can just start the webserver with:
```sh
./webserver
```

If you are developing your API and want to test the routes interactive you can use the tag 
```sh
./webserver --watch
```
and update the router.lua file without needing to restart the webserver (which starts really fast anyways).

## How to built it

As prequesetieris you need:

CMake
Lua
C Compiler

Also it only works on Mac and Linux (Only tested on Mac)

You can just built it with:
```sh
./build.sh
```
Thats it!

## Example
There is a example [routes.lua](routes.lua) in the root of the project and a example JS project in the [example](example) folder if you want to see how you could use the project!

## License
MIT License
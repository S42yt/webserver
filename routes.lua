port = 8080

routes = {
  ["/"] = { 
    cmd = "echo 'Hello, World!'",
    content_type = "text/plain; charset=utf-8"
  },
    ["/example"] = {
        cmd = "node example/example.js",
        content_type = "application/json; charset=utf-8"
    },
}


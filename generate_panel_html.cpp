#include "generate_panel_html.h"



std::string generate_panel_html() {
    const int N_SERVERS = 5;
    std::string FORM_ACTION = "console.cgi";
    std::string DOMAIN = "cs.nycu.edu.tw";
    std::vector<std::string> hosts;
    for (int i = 1; i <= 12; ++i) {
        hosts.push_back("nplinux" + std::to_string(i) + "." + DOMAIN);
    }
    std::vector<std::string> test_cases = { "t1.txt", "t2.txt", "t3.txt", "t4.txt", "t5.txt"};  // Placeholder for test cases

    std::ostringstream html;
    html << "Content-type: text/html\r\n\r\n";
    html << R"(
<!DOCTYPE html>
<html lang="en">
<head>
    <title>NP Project 3 Panel</title>
    <link rel="stylesheet" href="https://cdn.jsdelivr.net/npm/bootstrap@4.5.3/dist/css/bootstrap.min.css" integrity="sha384-TX8t27EcRE3e/ihU7zmQxVncDAy5uIKz4rEkgIXeMed4M0jlfIDPvg6uqKI2xXr2" crossorigin="anonymous">
    <link href="https://fonts.googleapis.com/css?family=Source+Code+Pro" rel="stylesheet">
    <link rel="icon" type="image/png" href="https://cdn4.iconfinder.com/data/icons/iconsimple-setting-time/512/dashboard-512.png">
    <style>
        * { font-family: 'Source Code Pro', monospace; }
    </style>
</head>
<body class="bg-secondary pt-5">
    <form action=")" << FORM_ACTION << R"(" method="GET">
        <table class="table mx-auto bg-light" style="width: inherit">
            <thead class="thead-dark">
                <tr>
                    <th scope="col">#</th>
                    <th scope="col">Host</th>
                    <th scope="col">Port</th>
                    <th scope="col">Input File</th>
                </tr>
            </thead>
            <tbody>
)";

    for (int i = 0; i < N_SERVERS; ++i) {
        html << R"(
            <tr>
                <th scope="row" class="align-middle">Session )" << (i + 1) << R"(</th>
                <td>
                    <div class="input-group">
                        <select name="h)" << i << R"(" class="custom-select">
                            <option></option>)";
        for (const auto& host : hosts) {
            html << "<option value=\"" << host << "\">" << host << "</option>";
        }
        html << R"(</select>
                        <div class="input-group-append">
                            <span class="input-group-text">.cs.nycu.edu.tw</span>
                        </div>
                    </div>
                </td>
                <td>
                    <input name="p)" << i << R"(" type="text" class="form-control" size="5" />
                </td>
                <td>
                    <select name="f)" << i << R"(" class="custom-select">
                        <option></option>)";
        for (const auto& test_case : test_cases) {
            html << "<option value=\"" << test_case << "\">" << test_case << "</option>";
        }
        html << R"(</select>
                </td>
            </tr>
)";
    }
    html << R"(
            <tr>
                <td colspan="3"></td>
                <td>
                    <button type="submit" class="btn btn-info btn-block">Run</button>
                </td>
            </tr>
        </tbody>
    </table>
</form>
</body>
</html>)";

    return html.str();
}
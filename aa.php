<?php
$id = $_POST["id"];
$pwd = $_POST["password"];
echo $id;
$password_hash = '암호자리';
if($id != '' && $pwd != ''){
    echo "asdfasf";
    $password_hash = hash("sha256", $id.$pwd);
}

echo "<p>".$password_hash."</p>";


?>

<!DOCTYPE html>
<html lang="en">
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>Document</title>
</head>
<body>
<form method="POST" action="aa.php">
    <label for="id">아이디</label>
    <input type="text" id="id" name="id" value="<?=$id?>">
    <label for="password">패스워드</label>
    <input type="text" id="password" name="password" value="<?=$password?>">
    <input type="submit" value="암호생성" id="ok"/>
</form>

</body>
</html>
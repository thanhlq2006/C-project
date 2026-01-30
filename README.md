# C-project
Olympics
A system that tracks the olympic medals of different nations. A nation is represented with the following data:
    name is the name of the nation, which is a string that can have arbitrary length.

    gold is the number of gold medals, which is a non-negative integer.

    silver is the number of silver medal, which is a non-negative integer.

    bronze is the number of bronze medals, which is a non-negative integer.

    The program should be able to support arbitrary number of nations.

System are able to process the following commands.

Add nation command, which adds a nation to the database.

    The command has the following format:
        A <name> 
    where <name> is the name name, which is an arbitrary length string.

    For example, a valid add nation command is as follows:
        A Finland

    Initially, the nations has 0 medals.

    If the nation with the specified name is already in the database, the program  print an error message.

Add medals command, which adds the specified medals to a nation.

    The command has the following format:
        M <name> <gold> <silver> <bronze>
    where:
        <name> is the nation name.

        <gold> is the number of gold medals to the country.

        <silver> is the number of silver medals to the country.

        <bronze> is the number of bronze medals to the country.

    For example, a valid add medals command is as follows:
        M Finland 0 1 1

    It shall add one silver and one bronze medal to Finland’s existing medals.

    Because of possible doping cases, negative adjustments are allowed so that the medal count arguments are signed integers. Although total medal counts cannot be negative, if the medal count argument is negative, the total medal count of a particular medal can be reduced.

    If the given nation does not exist in the database, an error message is printed.

Print database command, which displays the database content.

    The command has the following format:
        L

    It prints the stored nations on a separate line as follows:
        <name> <gold> <silver> <bronze>
        where the entries are the names of the nation data fields.

    For example, print database command output is as follows:
        China 2 2 0
        Finland 0 2 3
        SUCCESS

    The database entries are printed in the following order:

        The nations with higher number of gold medals should be printed first.

        If number of gold medals are equal, nations with higher number of silver medals should be printed above the others.

        If number of gold and silver medals are equal, the nations with higher number of bronze medals should be printed before the others.

        If their number of medals are the same, the nations can be printed in an arbitrary order.

Save to file command, which saves the database to a text file.

    The command has the following format:
        W <filename>
    where <filename> is the name of the text file.

    It writes the stored nations on separate lines as follows:
        <name> <gold> <silver> <bronze>
    where the entries are the names of the nation data fields.

    If an error occurs, it prints an error message.

Load from file command, which loads nations from a text file saved using Save to file command.

    The command has the following format:
        O <filename>
    where <filename> is the name of the text file.

    It assumes the stored nations are on a separate line in the format specified above.

    If an error occurs, it prints an error message.

    If the file is valid and loaded correctly, the current database is replaced with the entries loaded from the file.

Quit program command, which releases all allocated memory and exits the program.

    The command has the following format:
        Q
    This operation is implemented so that there are no prevent memory leaks.

Below is an example of possible command sequence.

    A China
    A Finland
    M China 2 1 1
    M Finland 0 0 1
    M China 1 3 1
    M China -1 0 0
    L
    W medals
    Q
After this, China has 2 gold medals, 4 silver, and 2 bronze, but Finland has only one bronze. When the table is printed, China should be shown before Finland. The table will be written to the text file “medals”.

import random
from django.shortcuts import render, redirect
import markdown2
from . import util

def create(request):
    if request.method == "POST":
        title = request.POST.get("title")
        content = request.POST.get("content")


        if util.get_entry(title) is not None:
            return render(request, "encyclopedia/error.html", {
                "message": "it is already exist, you can not make new one with the same name"
            })


        util.save_entry(title, content)


        return redirect("entry", title=title)


    return render(request, "encyclopedia/create.html")


def edit(request, title):
    if request.method == "POST":
        new_content = request.POST.get("content")
        util.save_entry(title, new_content)
        return redirect("entry", title=title)


    content = util.get_entry(title)
    return render(request, "encyclopedia/edit.html", {
        "title": title,
        "content": content
    })


def random_page(request):
    entries = util.list_entries()
    selected_entry = random.choice(entries)
    return redirect("entry", title=selected_entry)
